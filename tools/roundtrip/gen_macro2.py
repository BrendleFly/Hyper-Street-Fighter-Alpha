#!/usr/bin/env python3
"""Macro-mode generator for widen-family functions (ee-gcc 2.96).  v3.

v3: parametrized chain register ($2/$3 candidates per function), pure-asm
widen macros (SP_W8TO), SP_ADDR lui+addiu constants, register-asm-var
pinned call arguments (a0-a3), decode-first structuring (nested if/else
allowed), call return values via extern-u32 + temp.
"""
import glob
import os
import re
import struct
import subprocess
import sys
from collections import Counter

sys.path.insert(0, "/home/user/sfzfg/roundtrip/pilots")
import gen_c_family4 as G

ROOT = G.ROOT

# Addendum 46: registers the engine may pin as atoms — v0-a3 temps plus
# the callee-saved s-regs (whose atoms make gcc 2.95.x emit sq saves).
# Addendum 74: + $fp (30) — sq frames save it and gcc -O1 uses sp-based
# frames here, so binding it is consistent (cw-reg:30 class).
PIN = {2, 3, 4, 5, 6, 16, 17, 18, 19, 20, 21, 22, 23, 30}
# mutable set: structure_local adds 1 ($at) per-function when the
# body materializes $at-home constants (MOVE/ORIZ exact-opcode
# macros need the atom machinery; gcc would otherwise pick regs)


class Pseudo:
    """A word capstone cannot decode (sq/lq on the EE), decoded manually
    into the same .mnemonic/.op_str/.address shape capstone objects use."""

    def __init__(self, mn, op_str, address):
        self.mnemonic = mn
        self.op_str = op_str
        self.address = address
        self.bytes = b""


REG_NAMES = ["zero", "at", "v0", "v1", "a0", "a1", "a2", "a3",
             "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7",
             "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7",
             "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra"]


def load_insns_full(stem):
    """G.load_insns plus manual sq/lq decode and a garbage filter (capstone
    partially misdecodes EE words as dotted mnemonics with $w registers).
    Returns (va, size, insns); still truncated at genuinely unknown words."""
    va = int(stem[5:], 16)
    n = sum(1 for l in open(f"{ROOT}/ro9/{stem}.s")
            if l.strip().startswith(".word"))
    off = va - 0x1F0000
    img = G.img[off:off + n * 4]
    insns = []
    k = 0
    while k + 4 <= len(img):
        good = []
        for j, i in enumerate(G.md.disasm(img[k:], va + k)):
            # Addendum 55: check the RAW WORD opcode — capstone decodes
            # sq-family words (op 0x1F/0x1E/0x1B) as plausible SPECIAL3
            # insns (`ext $s4, $sp, 1, 1` — no $w, <=1 dot), which let a
            # PROLOGUE's sq saves slip through as alignment junk: the
            # strip then re-emitted them as raw .words after gcc's own
            # identical saves (0024F330 class, ~272B shift).  An sq word
            # must stop the capstone run and fall to the manual decode.
            wj = struct.unpack("<I", img[k + 4 * j: k + 4 * j + 4])[0]
            if ((wj >> 26) & 0x3F) in (0x1F, 0x1E, 0x1B):
                break
            if "$w" in i.op_str or i.mnemonic.count(".") > 1:
                break
            good.append(i)
        if good:
            insns.extend(good)
            k += 4 * len(good)
        if k + 4 > len(img):
            break
        w = struct.unpack("<I", img[k:k + 4])[0]
        op = (w >> 26) & 0x3F
        if op in (0x1F, 0x1E, 0x1B):
            rt = (w >> 16) & 0x1F
            rs = (w >> 21) & 0x1F
            imm = w & 0xFFFF
            if imm >= 0x8000:
                imm -= 0x10000
            mn = "lq" if op == 0x1B else "sq"
            insns.append(Pseudo(
                mn, "$%s, %#x($%s)" % (REG_NAMES[rt], imm, REG_NAMES[rs]),
                va + k))
            k += 4
        else:
            break
    return va, n * 4, insns

MACROS_T = r'''typedef unsigned int u32;
typedef unsigned short u16;
typedef signed char s8;
typedef signed int s32;
#define SP_SW0(off) __asm__ volatile("lui {B},0x7000\n\tsw $0," #off "({B})" : : : "{B}")
#define SP_SW0_R2(off) __asm__ volatile("lui $2,0x7000\n\tsw $0," #off "($2)" : : : "$2")
#define SP_SW0_R3(off) __asm__ volatile("lui $3,0x7000\n\tsw $0," #off "($3)" : : : "$3")
#define SP_SW_R2(off, v) __asm__ volatile("lui $2,0x7000\n\tsw %0," #off "($2)" :: "r"(v) : "$2")
#define SP_SW_R3(off, v) __asm__ volatile("lui $3,0x7000\n\tsw %0," #off "($3)" :: "r"(v) : "$3")
#define SP_SB_R2(off, v) __asm__ volatile("lui $2,0x7000\n\tsb %0," #off "($2)" :: "r"(v) : "$2")
#define SP_SB_R3(off, v) __asm__ volatile("lui $3,0x7000\n\tsb %0," #off "($3)" :: "r"(v) : "$3")
#define SP_SH_R2(off, v) __asm__ volatile("lui $2,0x7000\n\tsh %0," #off "($2)" :: "r"(v) : "$2")
#define SP_SH_R3(off, v) __asm__ volatile("lui $3,0x7000\n\tsh %0," #off "($3)" :: "r"(v) : "$3")
#define SP_LW(off) ({ register u32 r asm("{D}"); __asm__ volatile("lui {B},0x7000\n\tlw {B}," #off "({B})" : "=r"(r)); r; })
#define SP_LW0_R2(off) ({ register u32 r asm("$2"); __asm__ volatile("lui {B},0x7000\n\tlw $2," #off "({B})" : "=r"(r)); r; })
#define SP_LW0_R3(off) ({ register u32 r asm("$3"); __asm__ volatile("lui {B},0x7000\n\tlw $3," #off "({B})" : "=r"(r)); r; })
#define SP_LW_R3(off) ({ register u32 r asm("$3"); __asm__ volatile("lui $3,0x7000\n\tlw $3," #off "($3)" : "=r"(r)); r; })
#define SP_LW_R2(off) ({ register u32 r asm("$2"); __asm__ volatile("lui $2,0x7000\n\tlw $2," #off "($2)" : "=r"(r)); r; })
#define SP_LB(ch, k) ({ register s8 r asm("{D}"); __asm__ volatile("lui {B},0x7000\n\tlw {B}," #ch "({B})\n\tlb {D}," #k "({B})" : "=r"(r)); r; })
#define SP_LB0(k) ({ register s8 r asm("{D}"); __asm__ volatile("lui {B},0x7000\n\tlb {D}," #k "({B})" : "=r"(r)); r; })
#define SP_LB0_R2(k) ({ register s8 r asm("$2"); __asm__ volatile("lui {B},0x7000\n\tlb $2," #k "({B})" : "=r"(r)); r; })
#define SP_LB0_R3(k) ({ register s8 r asm("$3"); __asm__ volatile("lui {B},0x7000\n\tlb $3," #k "({B})" : "=r"(r)); r; })
#define SP_LH0(k) ({ register s32 r asm("{D}"); __asm__ volatile("lui {B},0x7000\n\tlh {D}," #k "({B})" : "=r"(r)); r; })
#define SP_LH0_R2(k) ({ register s32 r asm("$2"); __asm__ volatile("lui {B},0x7000\n\tlh $2," #k "({B})" : "=r"(r)); r; })
#define SP_LH0_R3(k) ({ register s32 r asm("$3"); __asm__ volatile("lui {B},0x7000\n\tlh $3," #k "({B})" : "=r"(r)); r; })
#define SP_LHU0(k) ({ register u32 r asm("{D}"); __asm__ volatile("lui {B},0x7000\n\tlhu {D}," #k "({B})" : "=r"(r)); r; })
#define SP_LHU0_R2(k) ({ register u32 r asm("$2"); __asm__ volatile("lui {B},0x7000\n\tlhu $2," #k "({B})" : "=r"(r)); r; })
#define SP_LHU0_R3(k) ({ register u32 r asm("$3"); __asm__ volatile("lui {B},0x7000\n\tlhu $3," #k "({B})" : "=r"(r)); r; })
#define SP_LBU0(k) ({ register u32 r asm("{D}"); __asm__ volatile("lui {B},0x7000\n\tlbu {D}," #k "({B})" : "=r"(r)); r; })
#define SP_LBU0_R2(k) ({ register u32 r asm("$2"); __asm__ volatile("lui {B},0x7000\n\tlbu $2," #k "({B})" : "=r"(r)); r; })
#define SP_LBU0_R3(k) ({ register u32 r asm("$3"); __asm__ volatile("lui {B},0x7000\n\tlbu $3," #k "({B})" : "=r"(r)); r; })
#define SP_LBU(ch, k) ({ register u32 r asm("{D}"); __asm__ volatile("lui {B},0x7000\n\tlw {B}," #ch "({B})\n\tlbu {D}," #k "({B})" : "=r"(r)); r; })
#define SP_LH16(ch, k) ({ register u32 r asm("{D}"); __asm__ volatile("lui {B},0x7000\n\tlw {B}," #ch "({B})\n\tlhu {D}," #k "({B})" : "=r"(r)); r; })
#define SP_LH(ch, k) ({ register s32 r asm("{D}"); __asm__ volatile("lui {B},0x7000\n\tlw {B}," #ch "({B})\n\tlh {D}," #k "({B})" : "=r"(r)); r; })
#define SP_SB0(ch, k) __asm__ volatile("lui {B},0x7000\n\tlw {B}," #ch "({B})\n\tsb $0," #k "({B})" : : : "{B}")
#define SP_SB(ch, k, v) __asm__ volatile("lui {B},0x7000\n\tlw {B}," #ch "({B})\n\tsb %0," #k "({B})" :: "r"(v) : "{B}")
#define SP_SH(ch, k, v) __asm__ volatile("lui {B},0x7000\n\tlw {B}," #ch "({B})\n\tsh %0," #k "({B})" :: "r"(v) : "{B}")
#define SP_SW(off, v) __asm__ volatile("lui {B},0x7000\n\tsw %0," #off "({B})" :: "r"(v) : "{B}")
#define SP_SW_W8(off, cval) __asm__ volatile("dsll32 {S},%0,0x18\n\tdsra32 {S},{S},0x18\n\tlui {B},0x7000\n\tsw {S}," #off "({B})" :: "r"(cval) : "{B}", "{S}")
#define SP_SW_W16(off, cval) __asm__ volatile("dsll32 {S},%0,0x10\n\tdsra32 {S},{S},0x10\n\tlui {B},0x7000\n\tsw {S}," #off "({B})" :: "r"(cval) : "{B}", "{S}")
#define SP_SW_W8_R2(off, cval) __asm__ volatile("dsll32 $2,%0,0x18\n\tdsra32 $2,$2,0x18\n\tlui {B},0x7000\n\tsw $2," #off "({B})" :: "r"(cval) : "{B}", "$2")
#define SP_SW_W8_R3(off, cval) __asm__ volatile("dsll32 $3,%0,0x18\n\tdsra32 $3,$3,0x18\n\tlui {B},0x7000\n\tsw $3," #off "({B})" :: "r"(cval) : "{B}", "$3")
#define SP_SW_W8_R4(off, cval) __asm__ volatile("dsll32 $4,%0,0x18\n\tdsra32 $4,$4,0x18\n\tlui {B},0x7000\n\tsw $4," #off "({B})" :: "r"(cval) : "{B}", "$4")
#define SP_SW_W8_R5(off, cval) __asm__ volatile("dsll32 $5,%0,0x18\n\tdsra32 $5,$5,0x18\n\tlui {B},0x7000\n\tsw $5," #off "({B})" :: "r"(cval) : "{B}", "$5")
#define SP_SW_W8_R6(off, cval) __asm__ volatile("dsll32 $6,%0,0x18\n\tdsra32 $6,$6,0x18\n\tlui {B},0x7000\n\tsw $6," #off "({B})" :: "r"(cval) : "{B}", "$6")
#define SP_SW_W16_R2(off, cval) __asm__ volatile("dsll32 $2,%0,0x10\n\tdsra32 $2,$2,0x10\n\tlui {B},0x7000\n\tsw $2," #off "({B})" :: "r"(cval) : "{B}", "$2")
#define SP_SW_W16_R3(off, cval) __asm__ volatile("dsll32 $3,%0,0x10\n\tdsra32 $3,$3,0x10\n\tlui {B},0x7000\n\tsw $3," #off "({B})" :: "r"(cval) : "{B}", "$3")
#define SP_SW_W16_R4(off, cval) __asm__ volatile("dsll32 $4,%0,0x10\n\tdsra32 $4,$4,0x10\n\tlui {B},0x7000\n\tsw $4," #off "({B})" :: "r"(cval) : "{B}", "$4")
#define SP_SW_W16_R5(off, cval) __asm__ volatile("dsll32 $5,%0,0x10\n\tdsra32 $5,$5,0x10\n\tlui {B},0x7000\n\tsw $5," #off "({B})" :: "r"(cval) : "{B}", "$5")
#define SP_SW_W16_R6(off, cval) __asm__ volatile("dsll32 $6,%0,0x10\n\tdsra32 $6,$6,0x10\n\tlui {B},0x7000\n\tsw $6," #off "({B})" :: "r"(cval) : "{B}", "$6")
#define SP_SB_D(off, v) __asm__ volatile("lui {B},0x7000
	sb %0," #off "({B})" :: "r"(v) : "{B}")
#define SP_SH_D(off, v) __asm__ volatile("lui {B},0x7000
	sh %0," #off "({B})" :: "r"(v) : "{B}")
#define SP_SW_D(off, v) __asm__ volatile("lui {B},0x7000
	sw %0," #off "({B})" :: "r"(v) : "{B}")
#define SP_LBW(ch, k) ({ register s32 r asm("{D}"); __asm__ volatile("lui {B},0x7000
	lw {B}," #ch "({B})
	lb {D}," #k "({B})
	dsll32 {D},{D},0x18
	dsra32 {D},{D},0x18" : "=r"(r)); r; })
#define SP_LHW(ch, k) ({ register s32 r asm("{D}"); __asm__ volatile("lui {B},0x7000
	lw {B}," #ch "({B})
	lh {D}," #k "({B})
	dsll32 {D},{D},0x10
	dsra32 {D},{D},0x10" : "=r"(r)); r; })
#define SP_W8TO(out, v) __asm__ volatile("dsll32 %0,%1,0x18\n\tdsra32 %0,%0,0x18" : "=r"(out) : "r"(v))
#define SP_W16TO(out, v) __asm__ volatile("dsll32 %0,%1,0x10\n\tdsra32 %0,%0,0x10" : "=r"(out) : "r"(v))
#define SP_ANDI(v, m) ({ register u32 r; __asm__ volatile("andi %0,%1," #m : "=r"(r) : "r"(v)); r; })
#define SP_ORI(v, m) ({ register u32 r; __asm__ volatile("ori %0,%1," #m : "=r"(r) : "r"(v)); r; })
#define SP_XORI(v, m) ({ register u32 r; __asm__ volatile("xori %0,%1," #m : "=r"(r) : "r"(v)); r; })
#define SP_ADDIU(v, m) ({ register u32 r; __asm__ volatile("addiu %0,%1," #m : "=r"(r) : "r"(v)); r; })
#define SP_SLL(v, s) ({ register u32 r; __asm__ volatile("sll %0,%1," #s : "=r"(r) : "r"(v)); r; })
#define SP_SRA(v, s) ({ register u32 r; __asm__ volatile("sra %0,%1," #s : "=r"(r) : "r"(v)); r; })
#define SP_SRL(v, s) ({ register u32 r; __asm__ volatile("srl %0,%1," #s : "=r"(r) : "r"(v)); r; })
#define SP_ADDR(h, l) ({ register u32 r; __asm__ volatile("lui %0," #h "\n\taddiu %0,%0," #l : "=r"(r)); r; })
#define SP_SW_ABS_R2(hi, lo, v) __asm__ volatile("lui $2," #hi "\n\tsw %0," #lo "($2)" :: "r"(v) : "$2")
#define SP_SW_ABS_R3(hi, lo, v) __asm__ volatile("lui $3," #hi "\n\tsw %0," #lo "($3)" :: "r"(v) : "$3")
#define SP_SW_ABS_R4(hi, lo, v) __asm__ volatile("lui $4," #hi "\n\tsw %0," #lo "($4)" :: "r"(v) : "$4")
#define SP_SW_ABS_R5(hi, lo, v) __asm__ volatile("lui $5," #hi "\n\tsw %0," #lo "($5)" :: "r"(v) : "$5")
#define SP_SW_ABS_R6(hi, lo, v) __asm__ volatile("lui $6," #hi "\n\tsw %0," #lo "($6)" :: "r"(v) : "$6")
#define SP_SB_ABS_R2(hi, lo, v) __asm__ volatile("lui $2," #hi "\n\tsb %0," #lo "($2)" :: "r"(v) : "$2")
#define SP_SB_ABS_R3(hi, lo, v) __asm__ volatile("lui $3," #hi "\n\tsb %0," #lo "($3)" :: "r"(v) : "$3")
#define SP_SB_ABS_R4(hi, lo, v) __asm__ volatile("lui $4," #hi "\n\tsb %0," #lo "($4)" :: "r"(v) : "$4")
#define SP_SB_ABS_R5(hi, lo, v) __asm__ volatile("lui $5," #hi "\n\tsb %0," #lo "($5)" :: "r"(v) : "$5")
#define SP_SB_ABS_R6(hi, lo, v) __asm__ volatile("lui $6," #hi "\n\tsb %0," #lo "($6)" :: "r"(v) : "$6")
#define SP_SH_ABS_R2(hi, lo, v) __asm__ volatile("lui $2," #hi "\n\tsh %0," #lo "($2)" :: "r"(v) : "$2")
#define SP_SH_ABS_R3(hi, lo, v) __asm__ volatile("lui $3," #hi "\n\tsh %0," #lo "($3)" :: "r"(v) : "$3")
#define SP_SH_ABS_R4(hi, lo, v) __asm__ volatile("lui $4," #hi "\n\tsh %0," #lo "($4)" :: "r"(v) : "$4")
#define SP_SH_ABS_R5(hi, lo, v) __asm__ volatile("lui $5," #hi "\n\tsh %0," #lo "($5)" :: "r"(v) : "$5")
#define SP_SH_ABS_R6(hi, lo, v) __asm__ volatile("lui $6," #hi "\n\tsh %0," #lo "($6)" :: "r"(v) : "$6")
#define SP_SW0_ABS_R2(hi, lo) __asm__ volatile("lui $2," #hi "\n\tsw $0," #lo "($2)" :: : "$2")
#define SP_SW0_ABS_R3(hi, lo) __asm__ volatile("lui $3," #hi "\n\tsw $0," #lo "($3)" :: : "$3")
#define SP_SW0_ABS_R4(hi, lo) __asm__ volatile("lui $4," #hi "\n\tsw $0," #lo "($4)" :: : "$4")
#define SP_SW0_ABS_R5(hi, lo) __asm__ volatile("lui $5," #hi "\n\tsw $0," #lo "($5)" :: : "$5")
#define SP_SW0_ABS_R6(hi, lo) __asm__ volatile("lui $6," #hi "\n\tsw $0," #lo "($6)" :: : "$6")
#define SP_SW_W8_ABS_R2(hi, lo, cval) __asm__ volatile("dsll32 $2,%0,0x18\n\tdsra32 $2,$2,0x18\n\tlui $2," #hi "\n\tsw $2," #lo "($2)" :: "r"(cval) : "$2")
#define SP_SW_W8_ABS_R3(hi, lo, cval) __asm__ volatile("dsll32 $3,%0,0x18\n\tdsra32 $3,$3,0x18\n\tlui $3," #hi "\n\tsw $3," #lo "($3)" :: "r"(cval) : "$3")
#define SP_SW_W8_ABS_R4(hi, lo, cval) __asm__ volatile("dsll32 $4,%0,0x18\n\tdsra32 $4,$4,0x18\n\tlui $4," #hi "\n\tsw $4," #lo "($4)" :: "r"(cval) : "$4")
#define SP_SW_W8_ABS_R5(hi, lo, cval) __asm__ volatile("dsll32 $5,%0,0x18\n\tdsra32 $5,$5,0x18\n\tlui $5," #hi "\n\tsw $5," #lo "($5)" :: "r"(cval) : "$5")
#define SP_SW_W8_ABS_R6(hi, lo, cval) __asm__ volatile("dsll32 $6,%0,0x18\n\tdsra32 $6,$6,0x18\n\tlui $6," #hi "\n\tsw $6," #lo "($6)" :: "r"(cval) : "$6")
#define SP_SW_W16_ABS_R2(hi, lo, cval) __asm__ volatile("dsll32 $2,%0,0x10\n\tdsra32 $2,$2,0x10\n\tlui $2," #hi "\n\tsw $2," #lo "($2)" :: "r"(cval) : "$2")
#define SP_SW_W16_ABS_R3(hi, lo, cval) __asm__ volatile("dsll32 $3,%0,0x10\n\tdsra32 $3,$3,0x10\n\tlui $3," #hi "\n\tsw $3," #lo "($3)" :: "r"(cval) : "$3")
#define SP_SW_W16_ABS_R4(hi, lo, cval) __asm__ volatile("dsll32 $4,%0,0x10\n\tdsra32 $4,$4,0x10\n\tlui $4," #hi "\n\tsw $4," #lo "($4)" :: "r"(cval) : "$4")
#define SP_SW_W16_ABS_R5(hi, lo, cval) __asm__ volatile("dsll32 $5,%0,0x10\n\tdsra32 $5,$5,0x10\n\tlui $5," #hi "\n\tsw $5," #lo "($5)" :: "r"(cval) : "$5")
#define SP_SW_W16_ABS_R6(hi, lo, cval) __asm__ volatile("dsll32 $6,%0,0x10\n\tdsra32 $6,$6,0x10\n\tlui $6," #hi "\n\tsw $6," #lo "($6)" :: "r"(cval) : "$6")
#define SP_LW_GP_R2(hi, lo, off) ({ register u32 r asm("$2"); __asm__ volatile("lui $2," #hi "\n\tlw $2," #lo "($2)\n\tlw $2," #off "($2)" : "=r"(r)); r; })
#define SP_LW_GP_R3(hi, lo, off) ({ register u32 r asm("$3"); __asm__ volatile("lui $3," #hi "\n\tlw $3," #lo "($3)\n\tlw $3," #off "($3)" : "=r"(r)); r; })
#define SP_LW_GP_R4(hi, lo, off) ({ register u32 r asm("$4"); __asm__ volatile("lui $4," #hi "\n\tlw $4," #lo "($4)\n\tlw $4," #off "($4)" : "=r"(r)); r; })
#define SP_LW_GP_R5(hi, lo, off) ({ register u32 r asm("$5"); __asm__ volatile("lui $5," #hi "\n\tlw $5," #lo "($5)\n\tlw $5," #off "($5)" : "=r"(r)); r; })
#define SP_LW_GP_R6(hi, lo, off) ({ register u32 r asm("$6"); __asm__ volatile("lui $6," #hi "\n\tlw $6," #lo "($6)\n\tlw $6," #off "($6)" : "=r"(r)); r; })
#define SP_LB_GP_R2(hi, lo, off) ({ register s32 r asm("$2"); __asm__ volatile("lui $2," #hi "\n\tlw $2," #lo "($2)\n\tlb $2," #off "($2)" : "=r"(r)); r; })
#define SP_LB_GP_R3(hi, lo, off) ({ register s32 r asm("$3"); __asm__ volatile("lui $3," #hi "\n\tlw $3," #lo "($3)\n\tlb $3," #off "($3)" : "=r"(r)); r; })
#define SP_LB_GP_R4(hi, lo, off) ({ register s32 r asm("$4"); __asm__ volatile("lui $4," #hi "\n\tlw $4," #lo "($4)\n\tlb $4," #off "($4)" : "=r"(r)); r; })
#define SP_LB_GP_R5(hi, lo, off) ({ register s32 r asm("$5"); __asm__ volatile("lui $5," #hi "\n\tlw $5," #lo "($5)\n\tlb $5," #off "($5)" : "=r"(r)); r; })
#define SP_LB_GP_R6(hi, lo, off) ({ register s32 r asm("$6"); __asm__ volatile("lui $6," #hi "\n\tlw $6," #lo "($6)\n\tlb $6," #off "($6)" : "=r"(r)); r; })
#define SP_LBU_GP_R2(hi, lo, off) ({ register u32 r asm("$2"); __asm__ volatile("lui $2," #hi "\n\tlw $2," #lo "($2)\n\tlbu $2," #off "($2)" : "=r"(r)); r; })
#define SP_LBU_GP_R3(hi, lo, off) ({ register u32 r asm("$3"); __asm__ volatile("lui $3," #hi "\n\tlw $3," #lo "($3)\n\tlbu $3," #off "($3)" : "=r"(r)); r; })
#define SP_LBU_GP_R4(hi, lo, off) ({ register u32 r asm("$4"); __asm__ volatile("lui $4," #hi "\n\tlw $4," #lo "($4)\n\tlbu $4," #off "($4)" : "=r"(r)); r; })
#define SP_LBU_GP_R5(hi, lo, off) ({ register u32 r asm("$5"); __asm__ volatile("lui $5," #hi "\n\tlw $5," #lo "($5)\n\tlbu $5," #off "($5)" : "=r"(r)); r; })
#define SP_LBU_GP_R6(hi, lo, off) ({ register u32 r asm("$6"); __asm__ volatile("lui $6," #hi "\n\tlw $6," #lo "($6)\n\tlbu $6," #off "($6)" : "=r"(r)); r; })
#define SP_LH_GP_R2(hi, lo, off) ({ register s32 r asm("$2"); __asm__ volatile("lui $2," #hi "\n\tlw $2," #lo "($2)\n\tlh $2," #off "($2)" : "=r"(r)); r; })
#define SP_LH_GP_R3(hi, lo, off) ({ register s32 r asm("$3"); __asm__ volatile("lui $3," #hi "\n\tlw $3," #lo "($3)\n\tlh $3," #off "($3)" : "=r"(r)); r; })
#define SP_LH_GP_R4(hi, lo, off) ({ register s32 r asm("$4"); __asm__ volatile("lui $4," #hi "\n\tlw $4," #lo "($4)\n\tlh $4," #off "($4)" : "=r"(r)); r; })
#define SP_LH_GP_R5(hi, lo, off) ({ register s32 r asm("$5"); __asm__ volatile("lui $5," #hi "\n\tlw $5," #lo "($5)\n\tlh $5," #off "($5)" : "=r"(r)); r; })
#define SP_LH_GP_R6(hi, lo, off) ({ register s32 r asm("$6"); __asm__ volatile("lui $6," #hi "\n\tlw $6," #lo "($6)\n\tlh $6," #off "($6)" : "=r"(r)); r; })
#define SP_LHU_GP_R2(hi, lo, off) ({ register u32 r asm("$2"); __asm__ volatile("lui $2," #hi "\n\tlw $2," #lo "($2)\n\tlhu $2," #off "($2)" : "=r"(r)); r; })
#define SP_LHU_GP_R3(hi, lo, off) ({ register u32 r asm("$3"); __asm__ volatile("lui $3," #hi "\n\tlw $3," #lo "($3)\n\tlhu $3," #off "($3)" : "=r"(r)); r; })
#define SP_LHU_GP_R4(hi, lo, off) ({ register u32 r asm("$4"); __asm__ volatile("lui $4," #hi "\n\tlw $4," #lo "($4)\n\tlhu $4," #off "($4)" : "=r"(r)); r; })
#define SP_LHU_GP_R5(hi, lo, off) ({ register u32 r asm("$5"); __asm__ volatile("lui $5," #hi "\n\tlw $5," #lo "($5)\n\tlhu $5," #off "($5)" : "=r"(r)); r; })
#define SP_LHU_GP_R6(hi, lo, off) ({ register u32 r asm("$6"); __asm__ volatile("lui $6," #hi "\n\tlw $6," #lo "($6)\n\tlhu $6," #off "($6)" : "=r"(r)); r; })
#define SP_LBW_GP_R2(hi, lo, off) ({ register s32 r asm("$2"); __asm__ volatile("lui $2," #hi "\n\tlw $2," #lo "($2)\n\tlb $2," #off "($2)\n\tdsll32 $2,$2,0x18\n\tdsra32 $2,$2,0x18" : "=r"(r)); r; })
#define SP_LBW_GP_R3(hi, lo, off) ({ register s32 r asm("$3"); __asm__ volatile("lui $3," #hi "\n\tlw $3," #lo "($3)\n\tlb $3," #off "($3)\n\tdsll32 $3,$3,0x18\n\tdsra32 $3,$3,0x18" : "=r"(r)); r; })
#define SP_LBW_GP_R4(hi, lo, off) ({ register s32 r asm("$4"); __asm__ volatile("lui $4," #hi "\n\tlw $4," #lo "($4)\n\tlb $4," #off "($4)\n\tdsll32 $4,$4,0x18\n\tdsra32 $4,$4,0x18" : "=r"(r)); r; })
#define SP_LBW_GP_R5(hi, lo, off) ({ register s32 r asm("$5"); __asm__ volatile("lui $5," #hi "\n\tlw $5," #lo "($5)\n\tlb $5," #off "($5)\n\tdsll32 $5,$5,0x18\n\tdsra32 $5,$5,0x18" : "=r"(r)); r; })
#define SP_LBW_GP_R6(hi, lo, off) ({ register s32 r asm("$6"); __asm__ volatile("lui $6," #hi "\n\tlw $6," #lo "($6)\n\tlb $6," #off "($6)\n\tdsll32 $6,$6,0x18\n\tdsra32 $6,$6,0x18" : "=r"(r)); r; })
#define SP_LHW_GP_R2(hi, lo, off) ({ register s32 r asm("$2"); __asm__ volatile("lui $2," #hi "\n\tlw $2," #lo "($2)\n\tlh $2," #off "($2)\n\tdsll32 $2,$2,0x10\n\tdsra32 $2,$2,0x10" : "=r"(r)); r; })
#define SP_LHW_GP_R3(hi, lo, off) ({ register s32 r asm("$3"); __asm__ volatile("lui $3," #hi "\n\tlw $3," #lo "($3)\n\tlh $3," #off "($3)\n\tdsll32 $3,$3,0x10\n\tdsra32 $3,$3,0x10" : "=r"(r)); r; })
#define SP_LHW_GP_R4(hi, lo, off) ({ register s32 r asm("$4"); __asm__ volatile("lui $4," #hi "\n\tlw $4," #lo "($4)\n\tlh $4," #off "($4)\n\tdsll32 $4,$4,0x10\n\tdsra32 $4,$4,0x10" : "=r"(r)); r; })
#define SP_LHW_GP_R5(hi, lo, off) ({ register s32 r asm("$5"); __asm__ volatile("lui $5," #hi "\n\tlw $5," #lo "($5)\n\tlh $5," #off "($5)\n\tdsll32 $5,$5,0x10\n\tdsra32 $5,$5,0x10" : "=r"(r)); r; })
#define SP_LHW_GP_R6(hi, lo, off) ({ register s32 r asm("$6"); __asm__ volatile("lui $6," #hi "\n\tlw $6," #lo "($6)\n\tlh $6," #off "($6)\n\tdsll32 $6,$6,0x10\n\tdsra32 $6,$6,0x10" : "=r"(r)); r; })
'''

REJECT = {}
LW_RE = re.compile(r"^SP_LW(?:(?:_R[23])?(?:0_R[23])?0?|_B\dD\d)\(0x([0-9A-F]+)\)$")
ATOM_PTR_RE = re.compile(r"^SP_([ra]\d+)$")
ABS_RE = re.compile(r"^\*\(volatile u32 \*\)0x([0-9A-F]+)$")
ARG_REGS = {4: "SP_a0", 5: "SP_a1", 6: "SP_a2", 7: "SP_a3"}

# Addendum 64: unpinned expression-macro families whose scratch result
# gcc freely chooses.  When a tie pins one to a dst register, tie_at
# emits the _T{dst} variant (alu_t_macro_def's "n"-immediate shape —
# same (v, imm) argument list as the unpinned macro).
UNPINNED_T = {
    "SP_ANDI": "andi", "SP_ORI": "ori", "SP_XORI": "xori",
    "SP_ADDIU": "addiu", "SP_SLL": "sll", "SP_SRA": "sra", "SP_SRL": "srl",
}


def gp_macro_def(kind, p, h, v):
    """Dynamic through-pointer macro: lui $H,hi; lw $P,lo($H); OP $V,off($P).
    kind: lw/lb/lbu/lh/lhu | lbw/lhw (widen-fused in-place on V)."""
    ops = {"lw": ("u32", "lw"), "lb": ("s32", "lb"), "lbu": ("u32", "lbu"),
           "lh": ("s32", "lh"), "lhu": ("u32", "lhu")}
    if kind in ("lbw", "lhw"):
        ct, op = "s32", "lb" if kind == "lbw" else "lh"
        sh = "0x18" if kind == "lbw" else "0x10"
        tail = f"\\n\\tdsll32 ${v},${v},{sh}\\n\\tdsra32 ${v},${v},{sh}"
        name = f"SP_{kind.upper()}_G{p}_{h}_{v}"
    else:
        ct, op = ops[kind]
        tail = ""
        name = f"SP_{op.upper()}_G{p}_{h}_{v}"
    define = (f"#define {name}(hi, lo, off) ({{ register {ct} r asm(\"${v}\"); "
              f"__asm__ volatile(\"lui ${h},\" #hi \"\\n\\tlw ${p},\" #lo \"(${h})"
              f"\\n\\t{op} ${v},\" #off \"(${p}){tail}\" : \"=r\"(r)); r; }})")
    return name, define


def abs_fused_macro_def(kind, B, D, W, hi, off):
    """ABS-global signed load with the widen pair fused in-place on W:
    lui $B,hi; lb/lh $D,off($B); dsll32 $W,$D,sh; dsra32 $W,$W,sh."""
    op = "lb" if kind == "lb" else "lh"
    sh = "0x18" if kind == "lb" else "0x10"
    name = f"SP_{kind.upper()}W_A{B}_{D}_{W}_{hi:X}_{off & 0xFFFF:X}"
    define = (f"#define {name} ({{ register s32 r asm(\"${W}\"); "
              f"__asm__ volatile(\"lui ${B},0x{hi:X}\\n\\t{op} ${D},{foff(off)}(${B})"
              f"\\n\\tdsll32 ${W},${D},{sh}\\n\\tdsra32 ${W},${W},{sh}\" "
              f": \"=r\"(r) : : \"{B}\", \"{D}\"); r; }})")
    return name, define


def hi_addu_macro_def(D, H, hi_first):
    """Pinned pointer + lui-constant add (Addendum 28): the original does
    `lui $H,hv; addu $D,$X,$H` (constant in its own register, addu —
    NOT daddu, NOT $at).  hi_first: the hi operand's position in the
    insn (t[1] vs t[2]).  Args: (hv, v)."""
    if hi_first:
        tpl = "addu %0,%1,%2"   # %1=_h, %2=v
        args = '"r"(_h), "r"(v)'
    else:
        tpl = "addu %0,%1,%2"   # %1=v, %2=_h
        args = '"r"(v), "r"(_h)'
    name = f"SP_ADDLUI_T{D}_{H}{'F' if hi_first else ''}"
    define = (f"#define {name}(hv, v) ({{ register u32 _h asm(\"${H}\"); "
              f"register u32 r asm(\"${D}\"); "
              f"__asm__ volatile(\"\" : \"=r\"(r) : \"r\"(v)); "
              f"__asm__ volatile(\"lui %0,%1\" : \"=r\"(_h) : \"n\"(hv)); "
              f"__asm__ volatile(\"{tpl}\" : \"=r\"(r) : {args}); r; }})")
    return name, define


def hi_op_macro_def(op, D, H):
    """Pinned hi-materialize + op pair (Addendum 25): the original does
    `lui $H,hv; op $D,$H,imm` — materializing the constant into its OWN
    pinned register keeps gcc from folding it into the destination."""
    name = f"SP_{op.upper()}HI_T{D}_{H}"
    define = (f"#define {name}(hv, i) ({{ register u32 _h asm(\"${H}\"); "
              f"register u32 r asm(\"${D}\"); "
              f"__asm__ volatile(\"lui %0,%1\" : \"=r\"(_h) : \"n\"(hv)); "
              f"__asm__ volatile(\"{op} %0,%1,%2\" : \"=r\"(r) "
              f": \"r\"(_h), \"n\"(i)); r; }})")
    return name, define


def abs_ws_macro_def(kind, B, S):
    """ABS-global WIDEN-store with SEPARATE base and scratch registers
    (the old single-register variants clobbered the widened value with
    the base lui).  kind: w8/w16.  Args: (hi, lo, cval)."""
    sh = "0x18" if kind == "w8" else "0x10"
    name = f"SP_{kind.upper()}_ABS_B{B}_S{S}"
    define = (f"#define {name}(hi, lo, cval) __asm__ volatile("
              f"\"dsll32 ${S},%0,{sh}\\n\\tdsra32 ${S},${S},{sh}"
              f"\\n\\tlui ${B},\" #hi \"\\n\\tsw ${S},\" #lo \"(${B})\" "
              f":: \"r\"(cval) : \"${B}\", \"${S}\")")
    return name, define


def chain2_macro_def(kind, B, D, W=None):
    """Two-level scratchpad access with ALL registers per-site:
    `lui $B,0x7000; lw $B,ch($B); OP $D,k($B)` — optionally widen-fused
    (kind lbw/lhw: pair in-place on $W, read from $D) or store-fused
    (kind lbsb/shsb: `lb $D,k1($B); sb $D,k2($B)`)."""
    types = {"lb": ("s32", "lb"), "lbu": ("u32", "lbu"), "lh": ("s32", "lh"),
             "lhu": ("u32", "lhu"), "lw": ("u32", "lw")}
    clob = ", ".join('"%s"' % r for r in ({B, D, W} if W else {B, D}))
    if kind in ("lbw", "lhw"):
        op = "lb" if kind == "lbw" else "lh"
        sh = "0x18" if kind == "lbw" else "0x10"
        name = f"SP_{kind.upper()}_T{B}_{D}_{W}"
        define = (f"#define {name}(ch, k) ({{ register s32 r asm(\"${W}\"); "
                  f"__asm__ volatile(\"lui ${B},0x7000\\n\\tlw ${B},\" #ch \"(${B})"
                  f"\\n\\t{op} ${D},\" #k \"(${B})\\n\\tdsll32 ${W},${D},{sh}"
                  f"\\n\\tdsra32 ${W},${W},{sh}\" : \"=r\"(r) : : {clob}); r; }})")
    elif kind in ("lbsb", "shsb"):
        op = "lb" if kind == "lbsb" else "lh"
        st = "sb" if kind == "lbsb" else "sh"
        name = f"SP_{kind.upper()}_T{B}_{D}"
        define = (f"#define {name}(ch, k1, k2) __asm__ volatile("
                  f"\"lui ${B},0x7000\\n\\tlw ${B},\" #ch \"(${B})"
                  f"\\n\\t{op} ${D},\" #k1 \"(${B})\\n\\t{st} ${D},\" #k2 \"(${B})\" "
                  f":: : {clob}, \"memory\")")
    else:
        ct, op = types[kind]
        name = f"SP_{op.upper()}_T{B}_{D}"
        define = (f"#define {name}(ch, k) ({{ register {ct} r asm(\"${D}\"); "
                  f"__asm__ volatile(\"lui ${B},0x7000\\n\\tlw ${B},\" #ch \"(${B})"
                  f"\\n\\t{op} ${D},\" #k \"(${B})\" : \"=r\"(r) : : \"{B}\"); r; }})")
    return name, define


def alu_t_macro_def(op, D, two=False):
    """Destination-pinned ALU op (Addendum 19): the result register comes
    from the ORIGINAL's insn, so gcc cannot choose (input values are
    themselves pinned asm-vars, so no copies are needed)."""
    if two:
        name = f"SP_{op.upper()}2_T{D}"
        define = (f"#define {name}(a, b) ({{ register u32 r asm(\"${D}\"); "
                  f"__asm__ volatile(\"{op} %0,%1,%2\" : \"=r\"(r) "
                  f": \"r\"(a), \"r\"(b)); r; }})")
    else:
        name = f"SP_{op.upper()}I_T{D}"
        define = (f"#define {name}(a, i) ({{ register u32 r asm(\"${D}\"); "
                  f"__asm__ volatile(\"{op} %0,%1,%2\" : \"=r\"(r) "
                  f": \"r\"(a), \"n\"(i)); r; }})")
    return name, define


def li_t_macro_def(D):
    """Destination-pinned constant materialization: addiu $D,$zero,imm."""
    name = f"SP_LI_T{D}"
    define = (f"#define {name}(i) ({{ register u32 r asm(\"${D}\"); "
              f"__asm__ volatile(\"addiu %0,$0,%1\" : \"=r\"(r) "
              f": \"n\"(i)); r; }})")
    return name, define


def addr_t_macro_def(D):
    """Destination-pinned lui+addiu address materialization."""
    name = f"SP_ADDR_T{D}"
    define = (f"#define {name}(h, l) ({{ register u32 r asm(\"${D}\"); "
              f"__asm__ volatile(\"lui %0,%1\\n\\taddiu %0,%0,%2\" "
              f": \"=r\"(r) : \"n\"(h), \"n\"(l)); r; }})")
    return name, define


def lui_t_macro_def(D):
    """Destination-pinned bare-lui constant materialization (Addendum 30):
    anchors an arg-home hi constant at the original lui's position."""
    name = f"SP_LUI_T{D}"
    define = (f"#define {name}(h) ({{ register u32 r asm(\"${D}\"); "
              f"__asm__ volatile(\"lui %0,%1\" : \"=r\"(r) : \"n\"(h)); r; }})")
    return name, define


def zstore_macro_def(op, B):
    """Zero store to the scratchpad at the ORIGINAL's width (Addendum 30):
    sb/sh zero stores were rendered as word SP_SW0 — wrong opcode."""
    name = f"SP_{op.upper()}0_R{B}"
    define = ('#define %s(off) __asm__ volatile("lui $%d,0x7000\\n\\t'
              '%s $0," #off "($%d)" : : : "$%d")' % (name, B, op, B, B))
    return name, define


def zptr_store_macro_def(op, P):
    """Zero store THROUGH A LOADED POINTER (Addendum 30): the store
    operand is hardwired to $0 — passing a literal 0 through the "r"
    constraint made gcc materialize it in a temp first (or $v0,$zero)."""
    name = f"SP_{op.upper()}0_P{P}"
    define = ('#define %s(pexp, off) ({ register u32 _p asm("$%d") = '
              '(u32)(pexp); __asm__ volatile("%s $0," #off "($%d)" '
              ': : : "memory"); })' % (name, P, op, P))
    return name, define


def cd_load_macro_def(op, B, D):
    """Chain-direct load with BOTH registers per-site (Addendum 24):
    lui $B,0x7000; OP $D,off($B).  op: LW/LB/LBU/LH/LHU."""
    ct = "s32" if op in ("LB", "LH") else "u32"
    name = f"SP_{op}_B{B}D{D}"
    define = (f"#define {name}(off) ({{ register {ct} r asm(\"${D}\"); "
              f"__asm__ volatile(\"lui ${B},0x7000\\n\\t{op.lower()} ${D},\" "
              f"#off \"(${B})\" : \"=r\"(r)); r; }})")
    return name, define


def cw_load_macro_def(op, B, D, W, sh):
    """One-level chain-direct load + widen pair fused (Addendum 37):
    `lui $B,0x7000; op $D,off($B); dsll32 $W,$D,sh; dsra32 $W,$W,sh` —
    the load hits the ORIGINAL's load-dst $D first; the widen pair goes
    to ITS dst $W (split when the original used two registers)."""
    name = f"SP_{op.upper()}W0_B{B}D{D}W{W}"
    if D == W:
        define = ('#define %s(off) ({ register s32 r asm("$%d"); '
                  '__asm__ volatile("lui $%d,0x7000\\n\\t%s %%0,%s($%d)'
                  '\\n\\tdsll32 %%0,%%0,%s\\n\\tdsra32 %%0,%%0,%s" '
                  ': "=r"(r) : : "$%d"); r; })'
                  % (name, W, B, op, '" #off "', B, sh, sh, B))
    else:
        define = ('#define %s(off) ({ register s32 r asm("$%d"); '
                  '__asm__ volatile("lui $%d,0x7000\\n\\t%s $%d,%s($%d)'
                  '\\n\\tdsll32 $%d,$%d,%s\\n\\tdsra32 $%d,$%d,%s" '
                  ': "=r"(r) : : "$%d","$%d"); r; })'
                  % (name, W, B, op, D, '" #off "', B,
                     W, D, sh, W, W, sh, B, D))
    return name, define


def atom_load_macro_def(op, P, D):
    """Load THROUGH a tied atom pointer (Addendum 32): the pointer register
    is baked in (SP_rP / arg_aP); the load is tied at its own position —
    used when the pointer load is NOT adjacent, where a fused chain2
    macro would re-materialize the pointer far from the original's load."""
    name = f"SP_{op.upper()}_A{P}D{D}"
    t = "s32" if op in ("lb", "lh") else "u32"
    pn = ARG_REGS[P] if P in ARG_REGS else f"SP_r{P}"
    define = ('#define %s(off) ({ register %s r asm("$%d"); '
              '__asm__ volatile("%s %%0,%%1($%d)" : "=r"(r) : "i"(off), '
              '"r"(%s)); r; })' % (name, t, D, op, P, pn))
    return name, define


def atom_load_add_macro_def(op, P, D):
    """Pointer ARITHMETIC then load (Addendum 38): the original does
    `addiu $P,$P,K; op $D,off($P)` in place on the tied atom's register —
    both insns in one macro (an un-emitted ALU step plus the load)."""
    name = f"SP_{op.upper()}AI{P}D{D}"
    pn = ARG_REGS[P] if P in ARG_REGS else f"SP_r{P}"
    define = ('#define %s(k, off) ({ register u32 r asm("$%d"); '
              '__asm__ volatile("addiu $%d,$%d," #k "\\n\\t%s %%0," #off '
              '"($%d)" : "=r"(r) : : "$%d"); r; })'
              % (name, D, P, P, op, P, P))
    return name, define


def ptr_store_macro(op, p, v, h=None):
    """Store through a pointer VALUE: materialize pexp into $p, store.
    op: sw/sb/sh.  v (optional) = the value's pinned register: the value
    is initialized BEFORE the pointer (insn order — gcc evaluation-order
    freedom killed by statement order)."""
    if v:
        name = f"SP_{op.upper()}_P{p}V{v}"
        define = (f"#define {name}(pexp, off, val) ({{ "
                  f"register u32 _v asm(\"${v}\") = (u32)(val); "
                  f"register u32 _p asm(\"${p}\") = (u32)(pexp); "
                  f"__asm__ volatile(\"{op} %0,\" #off \"(${p})\" "
                  f":: \"r\"(_v) : \"memory\"); }})")
    else:
        name = f"SP_{op.upper()}_P{p}"
        define = (f"#define {name}(pexp, off, val) ({{ register u32 _p asm(\"${p}\") = (u32)(pexp); "
                  f"__asm__ volatile(\"{op} %0,\" #off \"(${p})\" :: \"r\"(val) : \"memory\"); }})")
    return name, define


def rmw_macro(op, p, h, v):
    """Read-modify-write through an abs-global pointer, one macro:
    lui $H,hi; lw $P,lo($H); LOAD $V,off($P); addiu $V,$V,imm; op $V,off($P).
    op = the STORE mnemonic (sb/sh); the load is its read counterpart.
    Returns (name, define); the statement-expression value is the modified
    value, so the env can chain it."""
    load = {"sb": "lb", "sh": "lh"}[op]
    name = f"SP_RMW{op.upper()}_G{p}_{h}_{v}"
    define = (f"#define {name}(hi, lo, off, imm) ({{ register u32 _p asm(\"${p}\"); "
              f"register s32 _v asm(\"${v}\"); "
              f"__asm__ volatile(\"lui ${h},\" #hi \"\\n\\tlw ${p},\" #lo \"(${h})"
              f"\\n\\t{load} ${v},\" #off \"(${p})\\n\\taddiu ${v},${v},\" #imm "
              f"\"\\n\\t{op} ${v},\" #off \"(${p})\" : \"=&r\"(_v), \"=&r\"(_p)); _v; }})")
    return name, define


def foff(x):
    if x < 0:
        return "-0x%X" % -x
    if x >= 0x8000:
        return "-0x%X" % (0x10000 - x)
    return "0x%X" % x


def macros_for(base, data=None, widen=None):
    txt = MACROS_T.replace("{B}", base).replace("{D}", data or base)
    if widen is None:
        widen = "$4" if (data or base) != "$4" else "$5"
    return txt.replace("{S}", widen)


class Ctx:
    def __init__(self, base):
        self.base = base
        self.decls = []
        self.used_args = set()
        self.params = []        # incoming a0-a3, in order
        self.nc = [0]
        self.xj = 0             # cross-jump shared-else label counter
        self.xjlbl = {}         # inverted-if join address -> label (owner)
        self.xjn = 0            # fresh label counter
        self.endlbl = {}        # goto model: target addr -> label
        self.endlbl_placed = set()   # addresses whose label is emitted
        self.frame = None       # (K, ra_off, junk_insns) alignment frames
        self.sqjunk = None      # sq-frame alignment junk insns
        # Addendum EXT-SCRATCH: callee-saved regs the original clobbers
        # WITHOUT saving (ext $sN,$sp parity-scratch words — their raw
        # op-0x1F encoding collides with `sq $sN,off($sp)`).  These are
        # declared as FILE-SCOPE global register vars so gcc never
        # saves/restores them; extepi = bogus sq words spliced back into
        # the exit run by the verifier's postprocess_s (#EXTEPI marker).
        self.ext_scratch = frozenset()
        self.extepi = []
        self.extepi_a = []
        self.extepi_tail = False
        self.saveraw = False
        # Addendum BRANCH-CASCADE: cascade-target labels place ONLY in
        # the region that rendered the cascade (arm walks must not
        # steal them — the second test's arm placed T1 one block early).
        self.cas_tgts = set()
        self.cas_owner = {}
        self.sqlocals = None    # sq-frame volatile u32 local count
        self.gp = []            # dynamically emitted #define lines
        self.gp_seen = set()
        self.t_defs = {}        # Addendum 64: name -> def text (redirect)
        self.temp_map = {}      # expr text -> materialized temp name
        self.tn = 0

    def gp_def(self, name, line):
        self.t_defs[name] = line
        if name not in self.gp_seen:
            self.gp_seen.add(name)
            self.gp.append(line)


def sqorig_marker(sq_pro, sq_epi):
    """Addendum 63: encode the ORIGINAL frame layout as a marker the
    verifier's postprocess_s splices over gcc's own save/restore offsets
    (gcc anchors its var area at the frame BOTTOM, shifting s-regs up;
    the original anchors s-regs at 0 with its spill area above ra).
    For functions whose gcc layout already matches, the rewrite is an
    identity no-op."""
    def regnum(tok):
        tok = tok.lstrip("$")
        if tok.isdigit():
            return int(tok)
        return G.rname(tok)

    def run(insns):
        out = []
        for x in insns:
            parts = x.op_str.replace(" ", "").split(",")
            if len(parts) != 2 or not parts[1].endswith("($sp)"):
                continue
            rn = regnum(parts[0])
            if rn is None:
                continue
            off_s = parts[1][:-len("($sp)")]
            out.append("%d:%d" % (rn, int(off_s, 0) if off_s else 0))
        return ",".join(out)

    K = None
    for x in sq_pro:
        if x.mnemonic == "addiu":
            t = x.op_str.replace(" ", "").split(",")
            if len(t) == 3 and t[0] == "$sp" and t[1] == "$sp":
                K = -G.s16(int(t[2], 0))
    if K is None:
        return None
    # Addendum 65: pin the addiu pair too — 29:-K in the prologue map,
    # 29:+K in the epilogue map, so _rewrite_frame_run re-anchors gcc's
    # addiu $sp to the ORIGINAL frame size when gcc's own K' differs.
    p_run = run(sq_pro)
    e_run = run(sq_epi)
    p_map = "29:%d" % (-K) + ("," + p_run if p_run else "")
    e_map = "29:%d" % K + ("," + e_run if e_run else "")
    return "#SQORIG K=%d;P=%s;E=%s" % (K, p_map, e_map)


FRAME_RECIPES = {
    # (K, ra_off) -> volatile local list.  gcc law (empirical, Addendum
    # 45): K = align16(local_bytes) + 16, ra at K-16.
    (48, 32): ["u64", "u32", "u32", "u32"],
    (32, 16): ["u64", "u32"],
    (64, 48): ["u64", "u32", "u32", "u32", "u32", "u32", "u32", "u32",
               "u32"],
}


def strip_frame_align(insns):
    """strip_call_frame variant for frames with alignment-junk prologue
    insns (addu.qb/ext on $sp) and non-standard K/ra offsets (Addendum
    45).  Returns (body, K, ra_off, junk_insns) or None."""
    SP = 29

    def toks(x):
        return G.toks_of(x)

    def imm(x):
        return x if isinstance(x, int) else int(x, 0)

    if len(insns) < 8:
        return None
    t0 = toks(insns[0])
    if insns[0].mnemonic != "addiu" or G.rname(t0[0][1]) != SP \
            or G.rname(t0[1][1]) != SP:
        return None
    K = -G.s16(imm(t0[2][1]))
    t1 = toks(insns[1])
    if insns[1].mnemonic != "sd" or G.rname(t1[1][2]) != SP:
        return None
    RO = imm(t1[1][1])
    junk = []
    k = 2
    # Addendum 55: sq on $sp joins the junk run — the op-0x1F words that
    # capstone used to name `ext` now decode as sq (raw-opcode fix), and
    # dead ones are junk exactly as before
    while k < len(insns) and insns[k].mnemonic in ("addu.qb", "ext", "sq") \
            and SP in [G.rname(x[1]) for x in toks(insns[k]) if x[0] == "r"]:
        junk.append(insns[k])
        k += 1
    if not junk or (K, RO) not in FRAME_RECIPES:
        return None
    # exactly the prologue (2+junk) and epilogue (ld ra + addiu) may
    # touch $sp
    touches = [n for n, x in enumerate(insns) if "$sp" in x.op_str]
    if len(touches) != 2 + len(junk) + 2:
        return None
    e1 = touches[-2]
    e2 = touches[-1]
    if insns[e1].mnemonic != "ld" or "$ra" not in insns[e1].op_str:
        return None
    if insns[e2].mnemonic != "addiu":
        return None
    t2 = toks(insns[e2])
    if G.rname(t2[0][1]) != SP or G.rname(t2[1][1]) != SP:
        return None
    if imm(t2[2][1]) != K:
        return None
    if e2 + 1 >= len(insns) or insns[e2 + 1].mnemonic != "jr" \
            or "$ra" not in insns[e2 + 1].op_str:
        return None
    body = insns[2 + len(junk):e1] + [insns[e2 + 1]]
    return body, K, RO, junk


def strip_sq_frame(insns):
    """sq/lq frame (Addendum 46/47): addiu sp,-K [+ sd ra] + a run of
    sq saves INTERLEAVED with dead alignment junk (ext/addu.qb/subu.qb
    on $sp); epilogue lq/ld run (junk possible) + addiu sp,+K + jr.
    Returns (body, K, comp_tag, junk_insns) or None."""
    SP = 29
    if len(insns) < 10:
        return None
    t0 = G.toks_of(insns[0])
    if insns[0].mnemonic != "addiu" or G.rname(t0[0][1]) != SP \
            or G.rname(t0[1][1]) != SP:
        return None
    K = -G.s16(t0[2][1] if isinstance(t0[2][1], int)
               else int(t0[2][1], 0))

    def junky(x):
        return x.mnemonic in ("addu.qb", "subu.qb", "ext") \
            and "$sp" in x.op_str

    k = 1
    ra_off = None
    if insns[k].mnemonic == "sd" and "$ra" in insns[k].op_str:
        tt = G.toks_of(insns[k])
        ra_off = tt[1][1] if isinstance(tt[1][1], int) else int(tt[1][1], 0)
        k += 1
    # Addendum 55: collect the save-run entries with kinds; the DEAD/ALIVE
    # split (sq of an s-reg the body never uses = junk .word, else a real
    # save) happens once the body is known.  Before the raw-opcode fix in
    # load_insns_full these dead sq's decoded as ext/addu.qb and the run
    # loop relied on that; now sq-decoded dead words must classify here.
    run = []                       # (kind, insn) — kind: sq | junk
    while k < len(insns):
        if insns[k].mnemonic == "sq" and "$sp" in insns[k].op_str:
            run.append(("sq", insns[k]))
        elif junky(insns[k]):
            run.append(("junk", insns[k]))
        else:
            break
        k += 1
    n_sq = sum(1 for kk, _ in run if kk == "sq")
    junk = [x for kk, x in run if kk == "junk"]
    if n_sq < 2:
        return None
    pro = k
    m = len(insns)
    while m > pro and insns[m - 1].mnemonic == "nop":
        m -= 1
    if insns[m - 1].mnemonic != "jr" or "$ra" not in insns[m - 1].op_str:
        return None
    jr_idx = m - 1
    m -= 1
    t2 = G.toks_of(insns[m - 1])
    if insns[m - 1].mnemonic != "addiu" or G.rname(t2[0][1]) != SP:
        return None
    if G.s16(t2[2][1] if isinstance(t2[2][1], int)
             else int(t2[2][1], 0)) != K:
        return None
    m -= 1
    tail = []                      # epilogue-side potential junk, in order
    while m > pro and insns[m - 1].mnemonic in ("lq", "ld", "sq") \
            and "$sp" in insns[m - 1].op_str:
        m -= 1
    while m > pro and junky(insns[m - 1]):
        tail.append(insns[m - 1])
        m -= 1
    body = insns[pro:m] + [insns[jr_idx]]   # keep the jr (structure needs it)
    # Addendum 62 (EXPERIMENTAL, opt-in via SPILL=1): body sp touches may
    # be decoded as position-exact pinned spill asm.  STATUS: spill asm
    # emission itself lands byte-exactly in the .s, but candidates still
    # mismatch (347-561B) because gcc's FRAME LAYOUT LAW diverges — gcc
    # reserves vars=16 (no accesses found) anchoring s-regs at 16, while
    # the original anchors s-regs at 0 with its spill area ABOVE ra.
    # Pinning the call-result var (SP_rv) to $2 does NOT lift the
    # reservation.  Also: only ~1 of ~13 body sp touches reached the
    # hooks (11 consumed by earlier decode patterns — unexplained).
    # DEFAULT OFF — NOSPILL inverted to SPILL; gate-32 behavior unchanged.
    if any("$sp" in x.op_str for x in body[:-1]) \
            and not os.environ.get("SPILL"):
        return None
    # the body's s-reg set decides real saves vs dead junk
    used = set(re.findall(r"\$s([0-7])\b",
                          " ".join(x.op_str for x in body)))
    dead = [x for kk, x in run if kk == "sq"
            and re.match(r"\$s([0-7])\b", x.op_str)
            and re.match(r"\$s([0-7])\b", x.op_str).group(1) not in used]
    # Addendum EXT-SCRATCH: a sq save with NO matching ld/lq restore in
    # the epilogue is the ext-collision junk — its register is an
    # ext-scratch (body may use it; the original never saves it).
    def _sqent(x):
        t = G.toks_of(x)
        return (G.rname(t[0][1]),
                t[1][1] if isinstance(t[1][1], int) else int(t[1][1], 0))

    _restores = set()
    for x in insns[m:jr_idx + 2]:
        if x.mnemonic in ("ld", "lq") and "$sp" in x.op_str:
            _restores.add(_sqent(x))
    bogus = [x for kk, x in run if kk == "sq"
             and _sqent(x) not in _restores]
    dropids = set(map(id, dead)) | set(map(id, bogus))
    scratch = set(_sqent(x)[0] for x in bogus)
    if dropids:
        n_sq -= len(dropids)
        # rebuild in RUN ORDER (dead sq's and junky insns interleave in
        # the original; the .word block must preserve it)
        junk = [x for kk, x in run
                if kk == "junk" or (kk == "sq" and id(x) in dropids)] + tail
    else:
        junk = junk + tail
    if n_sq < 2:
        return None
    pro_insns = insns[:pro]
    epi_insns = insns[m:jr_idx + 2]          # restores + addiu + jr + nop
    return (body, K, "ee-gcc2.95.3-114", junk, ra_off, n_sq,
            pro_insns, epi_insns, frozenset(scratch))


def strip_leaf_frame(insns):
    """Addendum 65: leaf/SD frames — addiu sp,-K [+ run of sd/sq-to-sp
    saves] ... body ... [run of ld/lq-to-sp restores] addiu sp,+K; jr ra;
    nop — with NO sq-save requirement and NO junk requirement.  The
    186-function census class (sd-ra frames failing sq/no-sq-run(n=0)
    and align/no-junk-run) plus tiny leaf spill frames (addiu -0x10;
    sh/lh arg spills; addiu +0x10).  Body sp-touches are allowed (the
    spill hooks decode them); body addiu-sp (dynamic frames) is not.
    Returns the sq_frame tuple shape so the main-loop machinery is
    unchanged (comp_tag 2.96: these are not sq-prologue functions)."""
    SP = 29

    def imm(x):
        return x if isinstance(x, int) else int(x, 0)

    n = len(insns)
    if n < 4:
        return None
    t0 = G.toks_of(insns[0])
    if insns[0].mnemonic != "addiu" or G.rname(t0[0][1]) != SP \
            or G.rname(t0[1][1]) != SP:
        return None
    K = -G.s16(imm(t0[2][1]))
    # Addendum 88b: strip trailing nops FIRST — the shared-epilogue
    # shape (0021C7B0) carries TWO trailing nops after the jr, so the
    # old jr-at-n-2 check never matched it.
    while n > 0 and insns[n - 1].mnemonic == "nop":
        n -= 1
    if n < 4:
        return None
    if insns[n - 1].mnemonic != "jr" or "$ra" not in insns[n - 1].op_str:
        return None
    # Addendum 77: SHARED-EPILOGUE shape — the tail may be a BARE jr
    # (+nop) with NO addiu/ld restore: the ld-ra/addiu+K block sits
    # MID-FUNCTION (a shared exit other paths jump into; all paths then
    # continue through the post-epilogue code to the jr).
    te = G.toks_of(insns[n - 2])
    if insns[n - 2].mnemonic == "addiu" and G.rname(te[0][1]) == SP \
            and G.rname(te[1][1]) == SP and G.s16(imm(te[2][1])) == K:
        tail_mode = "full"
    elif insns[n - 2].mnemonic in ("ld", "lq") \
            and "$ra" in insns[n - 2].op_str \
            and "$sp" in insns[n - 2].op_str:
        tail_mode = "no-addiu"
    elif insns[n - 2].mnemonic not in ("ld", "lq", "addiu") \
            and "$sp" not in insns[n - 2].op_str:
        tail_mode = "shared"          # bare jr — mid-function epilogue
    else:
        return None

    def saveish(x):
        return x.mnemonic in ("sd", "sq") and "$sp" in x.op_str

    def restorish(x):
        return x.mnemonic in ("ld", "lq") and "$sp" in x.op_str

    k = 1
    ra_off = None
    if k < n and insns[k].mnemonic == "sd" and "$ra" in insns[k].op_str:
        tt = G.toks_of(insns[k])
        ra_off = imm(tt[1][1])
        k += 1
    while k < n and saveish(insns[k]):
        k += 1
    pro = k
    m = n - 2                       # before the epilogue addiu
    # Addendum EXT-SCRATCH: the tail walk also swallows sq words — a real
    # restore is ld/lq; `sq $sN,off($sp)` in restore position is the
    # ext-collision junk (raw word spliced back by #EXTEPI).
    while m > pro and (restorish(insns[m - 1])
                       or (insns[m - 1].mnemonic == "sq"
                           and "$sp" in insns[m - 1].op_str)):
        m -= 1
    # Addendum 65b: keep the jr in the body (sq-lane convention —
    # structure_local requires a trailing jr or raises no-jr).
    body = insns[pro:m] + [insns[n - 1]]
    # Addendum 77: shared-epilogue shape keeps the mid-function
    # ld-ra/addiu+K restore in the body — the decode emits the addiu
    # as raw bytes (the ld is skipped as an ra access) and the branch
    # machinery joins at it; a #SHEPI marker makes the verifier drop
    # gcc's own tail restore.
    if tail_mode == "shared":
        if any(x.mnemonic == "addiu" and "$sp" in x.op_str
               and not G.s16(imm(G.toks_of(x)[2][1])) > 0
               for x in body[:-1]):
            return None
    elif any(x.mnemonic == "addiu" and "$sp" in x.op_str
             for x in body[:-1]):
        return None
    pro_insns = insns[:pro]
    epi_insns = insns[m:n]
    # Addendum EXT-SCRATCH: classify bogus `sq` prologue saves — a save
    # whose (reg, off) has no matching ld/lq restore in the epilogue is
    # the ext-collision junk.  Bogus entries join the junk .word block;
    # their registers become ext-scratch (global register vars).
    def sqent(x):
        t = G.toks_of(x)
        return (G.rname(t[0][1]), imm(t[1][1]))

    restores = set()
    for x in epi_insns:
        if x.mnemonic in ("ld", "lq") and "$sp" in x.op_str:
            restores.add(sqent(x))
    junk = []
    scratch = set()
    # Addendum SCRATCH-NOSAVE: one ordered pass over the prologue —
    # bogus sq words (no matching restore = the ext collision) AND raw
    # .word / addu.qb / ext alignment junk join the junk .word block;
    # their registers (plus ANY s-reg the body uses but the pro run does
    # not save — the original clobbers it freely) become ext-scratch,
    # i.e. global register vars, so gcc's prologue stays [addiu][sd ra].
    for x in pro_insns[1:]:
        if x.mnemonic == "addiu":
            continue
        if saveish(x):
            if sqent(x) in restores:
                continue
            junk.append(x)
            scratch.add(sqent(x)[0])
        else:
            junk.append(x)
            mm = re.match(r"\$s([0-7])\b", x.op_str.split(",")[0])
            if mm:
                scratch.add(16 + int(mm.group(1)))
    saved_s = set(re.findall(r"\$s([0-7])\b",
                             " ".join(x.op_str for x in insns[1:pro]
                                      if saveish(x))))
    used_s = set(re.findall(r"\$s([0-7])\b",
                            " ".join(x.op_str for x in body)))
    scratch |= set(16 + int(s) for s in used_s - saved_s)
    return (body, K, "ee-gcc2.96", junk, ra_off, sum(
        1 for x in pro_insns[1:] if saveish(x)), pro_insns, epi_insns,
        frozenset(scratch))


CTX = None


def macro_decode_run(insns, env=None, nc=None):
    ctx = CTX
    if env is None:
        env = {}
    acts = []
    n = len(insns)
    pend_div = None          # Addendum 72: (op, rs, rt) awaiting mflo/mfhi

    def emit(t):
        acts.append(("mstmt", t))

    def declare_arg(rn):
        if rn not in ctx.used_args:
            ctx.used_args.add(rn)
            ctx.decls.append("    register u32 %s asm(\"$%d\");" % (ARG_REGS[rn], rn))

    def param_of(rn):
        """Treat a cold a0-a3 as an incoming parameter (K&R signature)."""
        if rn not in ctx.params:
            ctx.params.append(rn)
        return "arg_a%d" % (rn - 4)

    def tie_at(dst, calltext):
        """Materialize a pinned macro call AT ITS DECODED POSITION as an
        empty-volatile tie (Addendum 29).  Ties execute in program order, so
        a value the original produced here can no longer float into a later
        statement's argument evaluation (pinnify hoists at the consumer,
        which permutes order when two values feed one store).  The atom
        name matches pinnify's convention so decls dedupe.

        Addendum 64: T-VARIANT REDIRECTION — kill the extra-move class.
        A calltext whose macro computes its result into a FIXED register
        other than dst (a _T{r} variant with r != dst, or an unpinned
        family like SP_ANDI whose scratch gcc freely chooses) makes gcc
        emit the computation into $r and then `move $dst,$r` — the
        original computes DIRECTLY into dst.  Redirect: emit the _T{dst}
        variant of the same family (mechanical reg rewrite of the stored
        def, or the existing def generator for the unpinned alu
        families) and call that instead — the tie output constraint then
        matches the computation register and the move disappears."""
        mt = re.match(r"^([A-Za-z0-9_]+)\(", calltext)
        if mt:
            nm0 = mt.group(1)
            nn = None
            m2 = re.match(r"^(.*_T)(\d+)$", nm0)
            if m2:
                r = int(m2.group(2))
                if r != dst:
                    src_def = ctx.t_defs.get(nm0)
                    if src_def is not None:
                        nn = f"{m2.group(1)}{dst}"
                        ctx.gp_def(nn, re.sub(r"\$%d(?![0-9])" % r,
                                              "$%d" % dst, src_def))
            elif nm0 in UNPINNED_T:
                # take BOTH name and def from the generator — the
                # immediate-form families append an extra letter
                # (SP_ANDI -> generator name SP_ANDII_T{dst})
                nn, df = alu_t_macro_def(UNPINNED_T[nm0], dst)
                ctx.gp_def(nn, df)
            if nn is not None:
                calltext = nn + calltext[calltext.index("("):]
        if dst in ARG_REGS:
            declare_arg(dst)
            emit("__asm__ volatile(\"\" : \"=r\"(%s) : \"0\"(%s));"
                 % (ARG_REGS[dst], calltext))
            return ARG_REGS[dst]
        atom = f"SP_r{dst}"
        acts.append(("mdecl", f"register u32 {atom} asm(\"${dst}\");"))
        emit(f"__asm__ volatile(\"\" : \"=r\"({atom}) : \"0\"({calltext}));")
        return atom

    def setreg(dst, entry):
        # Addendum 29: a bound T-macro expression is materialized AT THIS
        # POSITION as a tie — the original produced the value here, and
        # deferred evaluation lets gcc permute independent statements.
        # Already-tied atoms pass through untouched.
        E = entry[2]
        if entry[1] == "u32" and isinstance(E, str) and \
                E.startswith("SP_") and "(" in E and E.endswith(")") and \
                not re.match(r"^SP_r\d+$", E):
            E = tie_at(dst, E)
            entry = ("val", "u32", E, None)
        if dst in ARG_REGS:
            declare_arg(dst)
            kind, E = entry[1], entry[2]
            if E != ARG_REGS[dst]:          # tied atoms are already placed
                if kind == "wraw":
                    emit("%s(%s, %s);"
                         % ("SP_W8TO" if entry[3] == "w8" else "SP_W16TO",
                            ARG_REGS[dst], E))
                else:
                    emit("%s = %s;" % (ARG_REGS[dst], E))
            env[dst] = ("val", "u32", ARG_REGS[dst], None)
        else:
            env[dst] = entry

    def wpair(dstreg, srcreg, sh_text):
        e = env.get(srcreg)
        if e is None:
            if os.environ.get("WDBG"):
                print(f"WDBG {va:08X} widen-orphan src=${srcreg} "
                      f"insn={insns[k].address:08X}", flush=True)
            raise G.Stop("widen-orphan")
        kind = {"0x18": "w8", "24": "w8", "0x10": "w16", "16": "w16"}.get(sh_text)
        if not kind:
            raise G.Stop("widen-sh")
        if e[1] == "wraw":
            setreg(dstreg, e)
            return
        if e[1] not in ("s32", "s8", "u32"):
            # u32 allowed (Addendum 18): the pair is explicit asm, so it is
            # byte-exact by construction whatever the C type of the source
            raise G.Stop("widen-src:" + e[1])
        wto = "SP_W8TO" if kind == "w8" else "SP_W16TO"
        if dstreg in ARG_REGS:
            declare_arg(dstreg)
            emit(f"{wto}({ARG_REGS[dstreg]}, {e[2]});")
            env[dstreg] = ("val", "u32", ARG_REGS[dstreg], None)
            return
        if dstreg in PIN:
            # Pinned widen-out (Addendum 29): the original's pair dst is
            # visible; a free temp lets gcc pick (it stacked both pairs of
            # a double widen into one reg — 00280800 class).  Same atom
            # naming as pinnify so decls dedupe.
            atom = f"SP_r{dstreg}"
            acts.append(("mdecl", f"register u32 {atom} asm(\"${dstreg}\");"))
            emit(f"{wto}({atom}, {e[2]});")
            env[dstreg] = ("val", "u32", atom, None)
            return
        nc[0] += 1
        tv = f"SP_w{nc[0]}"
        acts.append(("mdecl", f"u32 {tv};"))
        emit(f"{wto}({tv}, {e[2]});")
        env[dstreg] = ("val", "u32", tv, None)

    k = 0
    while k < n:
        i = insns[k]
        m = i.mnemonic
        t = G.toks_of(i)

        if m in ("nop", "jr") or m in G.MMI:
            k += 1
            continue
        if m == "ext" and len(t) == 4 and t[3][0] == "i" and int(t[3][1], 0) == 1:
            k += 1
            continue
        if m in ("sd", "ld") and t and t[0][1] == "ra":
            k += 1
            continue

        if m == "lui":
            dst = G.rname(t[0][1])
            imm = int(t[1][1], 0)
            if imm == 0x7000:
                # Addendum CHAIN-CONST: the expression text is the literal
                # (not an identifier) so consuming the chain VALUE in plain
                # C (`move $s0,$2` -> s0 = 0x70000000u) compiles — gcc
                # materializes it with lui exactly like the original.
                env[dst] = ("val", "chain", "0x70000000u", None)
            else:
                # Addendum 67: FUSED hi+load — `lui $H,hi; lw/lb/... $D,off($H)`
                # is ONE address materialization in the original.  The old
                # path tied the lui and dereferenced *(volatile*)0xADDR in
                # plain C, letting gcc split it into its own 3-insn
                # lui/ori/lw (00213D80 class, 545B diff).  Emit a per-site
                # macro pinned to BOTH original registers, tied at the
                # pair's position.
                nxt = insns[k + 1] if k + 1 < n else None
                if (nxt is not None and nxt.mnemonic in
                        ("lw", "lb", "lbu", "lhu", "lh") and dst in PIN):
                    nt = G.toks_of(nxt)
                    if (nt and nt[1][0] == "m"
                            and G.rname(nt[1][2]) == dst
                            and G.rname(nt[0][1]) in PIN):
                        D = G.rname(nt[0][1])
                        H = dst
                        loff = nt[1][1] if isinstance(nt[1][1], int) \
                            else int(nt[1][1], 0)
                        opu = {"lw": "W", "lb": "B", "lbu": "BU",
                               "lhu": "HU", "lh": "H"}[nxt.mnemonic]
                        nm = f"SP_HL{opu}_T{D}_H{H}"
                        df = (f"#define {nm}(h, o) ({{ register u32 r "
                              f"asm(\"${D}\"); __asm__ volatile("
                              f"\"lui ${H},%1\\n\\t{nxt.mnemonic} "
                              f"%0,%2(${H})\" : \"=r\"(r) : \"n\"(h), "
                              f"\"n\"(o)"
                              + (f" : \"${H}\"" if D != H else "")
                              + "); r; })")
                        ctx.gp_def(nm, df)
                        atom = tie_at(D, f"{nm}(0x{imm:X}, {foff(loff)})")
                        kd = {"lw": "u32", "lb": "s32", "lh": "s32",
                              "lbu": "u32", "lhu": "u32"}[nxt.mnemonic]
                        env[D] = ("val", kd, atom, None)
                        if H != D:
                            env[H] = ("val", "hi", str(imm), H)
                        k += 2
                        continue
                # Addendum 30/34: a PINNED-register hi constant is
                # materialized AT THE LUI'S POSITION (tied) — deferring
                # the fold to the consumer let gcc emit it after
                # intervening chains.  Skip when the NEXT insn consumes
                # it: the ADDR/hio/hi-addu macros re-materialize.
                # Addendum 54: the consumer may hold the hi reg in EITHER
                # source slot (`addu $3,$3,$2` with hi in $2) — checking
                # only t[1] tied the lui AND re-materialized inside the
                # hi-addu macro: a duplicate insn that shifted the whole
                # tail (00255110 class, 97-byte diff).
                if (dst in ARG_REGS or dst in PIN) and k + 1 < n:
                    nt = G.toks_of(insns[k + 1])
                    if not (insns[k + 1].mnemonic in
                            ("addiu", "ori", "xori", "andi", "addu", "add")
                            and len(nt) >= 3
                            and (G.rname(nt[1][1]) == dst
                                 or (nt[2][0] == "r"
                                     and G.rname(nt[2][1]) == dst))):
                        nm, df = lui_t_macro_def(dst)
                        ctx.gp_def(nm, df)
                        tie_at(dst, f"{nm}(0x{imm:X})")
                # spare = this lui's own register (needed to pin the
                # constant materialization in hi-op pair macros)
                env[dst] = ("val", "hi", str(imm), dst)
            k += 1
            continue

        if m in ("lw", "lq", "lb", "lbu", "lhu", "lh"):
            dst = G.rname(t[0][1])
            off, basereg = t[1][1], G.rname(t[1][2])
            if basereg == 29:
                # Addendum 62/84: body spill LOAD off the frame ($sp
                # base) — lq added for the 526-function late-save/
                # restore pool (mid-body sq/lq s-reg traffic).
                if dst not in PIN:
                    raise G.Stop(f"spill-dst:{dst}")
                atom = f"SP_r{dst}"
                acts.append(("mdecl",
                             f"register u32 {atom} asm(\"${dst}\");"))
                clob = '"memory"'
                if m == "lq":
                    # Addendum 85: the quad writes dst..dst+3 behind
                    # gcc's back — clobber the other registers so gcc
                    # invalidates cached values and re-reads the atoms.
                    for rr in range(dst + 1, dst + 4):
                        if 16 <= rr <= 23 or rr == 30:
                            clob += f', "${rr}"'
                emit(f'__asm__ volatile("{m} %0,{foff(off)}($sp)" '
                     f': "=r"({atom}) :: {clob});')
                env[dst] = ("val", "s32" if m in ("lb", "lh") else "u32",
                            atom, None)
                k += 1
                continue
            base = env.get(basereg)
            if base is None:
                raise G.Stop("load-cold")
            if base[1] == "chain":
                # Per-site chain register: the macro must use the SAME
                # register the ORIGINAL used as this load's base (a second
                # chain in $3 inside a $2-config function is common after a
                # call clobbers $v0).  Plain SP_LW is the config's own reg.
                if m == "lw":
                    opu = "LW"
                elif m in ("lb", "lbu", "lh", "lhu"):
                    opu = m.upper()
                else:
                    opu = None
                if opu:
                    # per-site BOTH registers (Addendum 24): base = the
                    # original's lui dst, value = the load's dst.
                    if basereg not in PIN or \
                            dst not in PIN:
                        raise G.Stop(f"cd-reg:{basereg}/{dst}")
                    # Addendum 37: a widen pair on the load's dst fuses
                    # into a one-level load+widen macro tied here.
                    if m in ("lb", "lh") and k + 2 < n and \
                            insns[k + 1].mnemonic == "dsll32" and \
                            insns[k + 2].mnemonic == "dsra32":
                        sh = insns[k + 1].op_str.split(",")[-1].strip()
                        if sh in ("0x18", "24", "0x10", "16"):
                            W = G.rname(G.toks_of(insns[k + 1])[0][1])
                            if W not in PIN:
                                raise G.Stop(f"cw-reg:{W}")
                            nm, df = cw_load_macro_def(m, basereg, dst, W, sh)
                            ctx.gp_def(nm, df)
                            watom = tie_at(W, f"{nm}({foff(off)})")
                            env[W] = ("val", "s32", watom, None)
                            if dst != W:
                                env.pop(dst, None)
                            k += 3
                            continue
                    nm, df = cd_load_macro_def(opu, basereg, dst)
                    ctx.gp_def(nm, df)
                    k2t = "s32" if m in ("lb", "lh") else "u32"
                    nxt = insns[k + 1] if k + 1 < n else None
                    nbase = G.rname(G.toks_of(nxt)[1][2]) \
                        if nxt is not None and \
                        nxt.mnemonic in ("lw", "lb", "lbu", "lh", "lhu") \
                        else None
                    if nbase == dst and dst == basereg:
                        # a through-load follows: keep the call TEXT so the
                        # u32 path fuses both levels into one chain2 macro
                        # at the follow-on's position (same insn sequence,
                        # so program order is preserved)
                        env[dst] = ("val", k2t, f"{nm}({foff(off)})", None)
                    else:
                        # Tied AT ITS POSITION (Addendum 29): the original's
                        # load runs in program order, not at its consumer.
                        atom = tie_at(dst, f"{nm}({foff(off)})")
                        # spare = (call text, load address): a follow-on
                        # load through this pointer re-parses the chain
                        # offset (LW_RE) and checks ADJACENCY before
                        # fusing a chain2 macro (Addendum 32)
                        env[dst] = ("val", k2t, atom,
                                    (f"{nm}({foff(off)})", i.address))
                else:
                    raise G.Stop("chain-direct:" + m)
            elif base[1] == "u32":
                # A TIED pointer (spare = (text, addr)) is already emitted
                # at its position — a fused chain2 macro would re-emit the
                # pointer load, so through-loads go via the 1-insn
                # atom-load (Addendum 32).  Fusion is for DEFERRED text
                # entries only (never separately emitted).
                spare = base[3]
                tied = isinstance(spare, tuple)
                ptext = (spare[0] if tied else (spare or base[2]))
                # Addendum 38: pointer ARITHMETIC — the base is a tied ATOM
                # (the addiu step on a pinned reg emitted its own tie, which
                # IS the original's addiu; this load goes through the atom)
                am = ATOM_PTR_RE.match(base[2] if isinstance(base[2], str)
                                       else "")
                if am and not tied:
                    P = (int(am.group(1)[1:]) if am.group(1)[0] == "r"
                         else 4 + int(am.group(1)[1:]))
                    if P in PIN:
                        anm, adf = atom_load_macro_def(m, P, dst)
                        ctx.gp_def(anm, adf)
                        aatom = tie_at(dst, f"{anm}({foff(off)})")
                        k2t = "s32" if m in ("lb", "lh") else "u32"
                        env[dst] = ("val", k2t, aatom, None)
                        k += 1
                        continue
                mm = LW_RE.match(ptext)
                if not mm:
                    raise G.Stop("chain-computed")
                ch = int(mm.group(1), 16)
                k2t = "s32" if m in ("lb", "lh") else "u32"
                if tied:
                    anm, adf = atom_load_macro_def(m, basereg, dst)
                    ctx.gp_def(anm, adf)
                    aatom = tie_at(dst, f"{anm}({foff(off)})")
                    env[dst] = ("val", k2t, aatom, None)
                    k += 1
                    continue
                if m == "lw":
                    # Addendum 54: same fused two-level treatment as the
                    # byte/half loads below — the DEFERRED chain pointer is
                    # consumed by the immediately-following through-load
                    # (the only way the deferral arises), so
                    # [lui;lw ch;lw k] at THIS position is the original's
                    # exact insn run.  The old one-level SP_LW(off) render
                    # dropped the pointer level entirely (00267940 class,
                    # 6-byte diff: lw $2,0x1118($2);lw $3,0x40($2) became
                    # lw $2,0x40($2);move $3,$2).
                    if basereg not in PIN or dst not in PIN:
                        raise G.Stop(f"chain2-reg:{basereg}/{dst}")
                    nm, df = chain2_macro_def("lw", basereg, dst)
                    ctx.gp_def(nm, df)
                    atom = tie_at(dst, f"{nm}(0x{ch:X}, {foff(off)})")
                    env[dst] = ("val", "u32", atom, None)
                elif m in ("lb", "lbu", "lh", "lhu"):
                    # Per-site two-level access (Addendum 16): B/D/W
                    # registers come from the ORIGINAL's insns, not the
                    # config.  Lookahead: widen pair -> lbw/lhw variant;
                    # same-pointer byte store -> fused lbsb/shsb.
                    B = basereg
                    D = dst
                    nxt = insns[k + 1] if k + 1 < n else None
                    st_t = G.toks_of(nxt) if nxt is not None else None
                    st_store = (nxt is not None and nxt.mnemonic in ("sb", "sh")
                                and st_t and G.rname(st_t[0][1]) == D
                                and G.rname(st_t[1][2]) == dst)
                    pair = None
                    if (k + 3 < n and insns[k + 2].mnemonic == "dsll32"
                            and insns[k + 3].mnemonic == "dsra32"):
                        pair = insns[k + 2].op_str.split(",")[-1].strip()
                    if pair in ("0x18", "24", "0x10", "16"):
                        W = G.rname(G.toks_of(insns[k + 2])[0][1])
                        if B not in PIN or D not in PIN \
                                or W not in PIN:
                            raise G.Stop(f"chain2-reg:{B}/{D}/{W}")
                        kind = "lbw" if pair in ("0x18", "24") else "lhw"
                        nm, df = chain2_macro_def(kind, B, D, W)
                        ctx.gp_def(nm, df)
                        # Addendum 36: tied at the load's own position
                        watom = tie_at(W, f"{nm}(0x{ch:X}, {foff(off)})")
                        env[W] = ("val", "s32", watom, None)
                        if dst != W and dst != D:
                            env[dst] = ("val", "u32", base[2], None)
                        else:
                            env.pop(dst, None)
                        k += 4
                        continue
                    if st_store:
                        soff = st_t[1][1] if isinstance(st_t[1][1], int) \
                            else int(st_t[1][1], 0)
                        if B not in PIN or D not in PIN:
                            raise G.Stop(f"chain2-reg:{B}/{D}")
                        kind = "lbsb" if nxt.mnemonic == "sb" else "shsb"
                        nm, df = chain2_macro_def(kind, B, D)
                        ctx.gp_def(nm, df)
                        emit(f"{nm}(0x{ch:X}, {foff(off)}, {foff(soff)});")
                        env.pop(dst, None)
                        env.pop(D, None)
                        k += 2
                        continue
                    if B not in PIN or D not in PIN:
                        raise G.Stop(f"chain2-reg:{B}/{D}")
                    nm, df = chain2_macro_def(m, B, D)
                    ctx.gp_def(nm, df)
                    k2t = "s32" if m in ("lb", "lh") else "u32"
                    # Addendum 36: tied at the through-load's own position
                    catom = tie_at(D, f"{nm}(0x{ch:X}, {foff(off)})")
                    env[D] = ("val", k2t, catom, None)
                    # D == dst: the pointer register now holds the VALUE
                    # (already stored above — do NOT pop it).  D != dst:
                    # the pointer register survives untouched.
                else:
                    raise G.Stop("chain-computed")
            elif base[1] == "hi":
                addr = (int(base[2]) << 16) + off
                # GP fusion: a through-pointer access on the pointer this
                # abs load produces (`lui $H,hi; lw $P,lo($H); OP $V,off($P)
                # [; addiu $V,$V,imm; OP $V,off($P)]`) is self-contained.
                # Registers are per-site: P = this load's dest, H = this
                # load's base (the lui'd hi), V = the through-op's dest.
                nxt = insns[k + 1] if k + 1 < n else None
                gpf = None
                if nxt is not None and nxt.mnemonic in ("lb", "lbu", "lh",
                                                        "lhu", "lw"):
                    nt = G.toks_of(nxt)
                    if nt and G.rname(nt[1][2]) == dst:
                        noff = nt[1][1] if isinstance(nt[1][1], int) else int(nt[1][1], 0)
                        V = G.rname(nt[0][1])
                        H = basereg
                        hi_s = "0x%X" % int(base[2])
                        # RMW lookahead: addiu V,V,imm then sb/sh V,noff($P)
                        rmw = None
                        if (k + 3 < n and V in PIN
                                and insns[k + 2].mnemonic == "addiu"):
                            at = G.toks_of(insns[k + 2])
                            if (G.rname(at[0][1]) == V
                                    and G.rname(at[1][1]) == V):
                                st = G.toks_of(insns[k + 3]) if k + 3 < n else None
                                if (st and insns[k + 3].mnemonic in ("sb", "sh")
                                        and G.rname(st[0][1]) == V
                                        and G.rname(st[1][2]) == dst
                                        and (st[1][1] if isinstance(st[1][1], int)
                                             else int(st[1][1], 0)) == noff):
                                    aimm = at[2][1]
                                    if isinstance(aimm, str):
                                        aimm = int(aimm, 0)
                                    if aimm < 0:
                                        aimm += 0x10000
                                    rmw = (insns[k + 3].mnemonic, aimm)
                        if rmw and H in PIN and V in PIN:
                            nm, df = rmw_macro(rmw[0], dst, H, V)
                            ctx.gp_def(nm, df)
                            # Emit as a statement: the STORE is a side
                            # effect.  The macro's value is NOT captured —
                            # capturing would re-evaluate if V is read
                            # again; a later cold read of V rejects safely.
                            emit(f"{nm}({hi_s}, {foff(off)}, {foff(noff)}, "
                                 f"{rmw[1]});")
                            env[dst] = ("val", "u32",
                                        f"*(volatile u32 *)0x{addr & 0xFFFFFFFF:X}", None)
                            k += 4
                            continue
                        pair = None
                        if (k + 3 < n and insns[k + 2].mnemonic == "dsll32"
                                and insns[k + 3].mnemonic == "dsra32"):
                            pair = insns[k + 2].op_str.split(",")[-1].strip()
                        if H in PIN and V in PIN:
                            if pair in ("0x18", "24") and V == G.rname(
                                    G.toks_of(insns[k + 2])[0][1]):
                                nm, df = gp_macro_def("lbw", dst, H, V)
                                ctx.gp_def(nm, df)
                                env[V] = ("val", "s32",
                                          f"{nm}({hi_s}, {foff(off)}, {foff(noff)})", None)
                                if dst != V:
                                    env[dst] = ("val", "u32",
                                                f"*(volatile u32 *)0x{addr & 0xFFFFFFFF:X}", None)
                                k += 4
                                continue
                            if pair in ("0x10", "16") and V == G.rname(
                                    G.toks_of(insns[k + 2])[0][1]):
                                nm, df = gp_macro_def("lhw", dst, H, V)
                                ctx.gp_def(nm, df)
                                env[V] = ("val", "s32",
                                          f"{nm}({hi_s}, {foff(off)}, {foff(noff)})", None)
                                if dst != V:
                                    env[dst] = ("val", "u32",
                                                f"*(volatile u32 *)0x{addr & 0xFFFFFFFF:X}", None)
                                k += 4
                                continue
                            kind = nxt.mnemonic
                            nm, df = gp_macro_def(kind, dst, H, V)
                            ctx.gp_def(nm, df)
                            k2 = {"lb": "s32", "lh": "s32"}.get(kind, "u32")
                            env[V] = ("val", k2,
                                      f"{nm}({hi_s}, {foff(off)}, {foff(noff)})", None)
                            if dst != V:
                                # keep the pointer only when it lives in a
                                # DIFFERENT register than the loaded value
                                env[dst] = ("val", "u32",
                                            f"*(volatile u32 *)0x{addr & 0xFFFFFFFF:X}", None)
                            k += 2
                            continue
                ct = {"lw": "u32", "lbu": "u8", "lhu": "u16", "lh": "s16",
                      "lb": "s8"}[m]
                expr = f"*(volatile {ct} *)0x{addr & 0xFFFFFFFF:X}"
                spare = ("abs", m, basereg, dst, int(base[2]), off) \
                    if m in ("lb", "lh") else None
                env[dst] = ("val", "u32" if ct not in ("s16", "s8") else "s32",
                            expr, spare)
            else:
                raise G.Stop("load-base:" + str(base[1]))
            if (m in ("lb", "lh") and k + 2 < n
                    and insns[k + 1].mnemonic == "dsll32"
                    and insns[k + 2].mnemonic == "dsra32"):
                sh = insns[k + 1].op_str.split(",")[-1].strip()
                if {"0x18", "24", "0x10", "16"} & {sh}:
                    # CHAIN-DIRECT load + widen pair (Addendum 22): fuse the
                    # pair in-place on the load's own per-site dst (or the
                    # pair's split dst) — no SP_w plain-var temp (those get
                    # gcc homes + copies).  Base = this config's {B}.
                    base_e0 = env.get(dst)
                    if base_e0 is not None:
                        m0 = re.match(r"^SP_L([HB])0_R(\d)\(", base_e0[2])
                        if m0:
                            t2w = G.toks_of(insns[k + 1])
                            wdst = G.rname(t2w[0][1]) if t2w else dst
                            if wdst not in PIN or \
                                    dst not in PIN:
                                raise G.Stop(f"cw-reg:{dst}/{wdst}")
                            op = "LB" if m0.group(1) == "B" else "LH"
                            shn = "0x18" if sh in ("0x18", "24") else "0x10"
                            if wdst == dst:
                                nm = f"SP_{op}WI0_T{dst}"
                                df = (f"#define {nm}(k) ({{ register s32 r "
                                      f"asm(\"${dst}\"); __asm__ volatile("
                                      f"\"lui {ctx.base},0x7000\\n\\t"
                                      f"{op.lower()} ${dst},\" #k \"({ctx.base})"
                                      f"\\n\\tdsll32 ${dst},${dst},{shn}"
                                      f"\\n\\tdsra32 ${dst},${dst},{shn}\" : "
                                      f"\"=r\"(r)); r; }})")
                                ctx.gp_def(nm, df)
                                env[dst] = ("val", "s32",
                                            f"{nm}({foff(off)})", None)
                            else:
                                # split dst: raw load stays live in $dst —
                                # pin only the WIDEN over the raw expression
                                nm = f"SP_{op}WI_T{wdst}"
                                df = (f"#define {nm}(v) ({{ register s32 r "
                                      f"asm(\"${wdst}\"); __asm__ volatile("
                                      f"\"dsll32 %0,%1,{shn}"
                                      f"\\n\\tdsra32 %0,%0,{shn}\" : "
                                      f"\"=r\"(r) : \"r\"(v)); r; }})")
                                ctx.gp_def(nm, df)
                                env[wdst] = ("val", "s32",
                                             f"{nm}({base_e0[2]})", None)
                            k += 3
                            continue
                    # STORE-FUSION: lb/lh; dsll32; dsra32; lui; sw ->
                    # SP_SW_W8/W16(off, load_expr).  The original keeps the
                    # widen pair and the store as one contiguous block; a
                    # separate SP_W16TO temp would change register choices.
                    if (k + 4 < n and insns[k + 3].mnemonic == "lui"
                            and insns[k + 4].mnemonic == "sw"):
                        t2 = G.toks_of(insns[k + 1])
                        wdst = G.rname(t2[0][1]) if t2 else dst
                        t4 = G.toks_of(insns[k + 4])
                        t3 = G.toks_of(insns[k + 3])
                        if (t4 and t3 and G.rname(t4[0][1]) == wdst
                                and G.rname(t3[0][1]) == G.rname(t4[1][2])):
                            le = env.get(dst)
                            if le is None:
                                raise G.Stop("fused-store-noexpr")
                            # Per-site scratch: emit the variant whose
                            # fixed widen register matches the ORIGINAL's
                            # dsll32 destination.  Scratch == chain base is
                            # FINE: the R-variant re-establishes the base
                            # with a fresh lui after consuming the scratch.
                            if wdst not in PIN:
                                raise G.Stop(f"widen-scratch:{wdst}")
                            fam = "SP_SW_W8" if sh in ("0x18", "24") else "SP_SW_W16"
                            t3imm = int(t3[1][1], 0)
                            t3dst = G.rname(t3[0][1])
                            if t3imm == 0x7000:
                                # scratchpad store: BOTH registers come
                                # from the original's insns (scratch =
                                # pair dst, base = the store's own chain
                                # lui dst) — a two-reg literal macro.
                                # Single-reg variants collided (lui
                                # clobbered the widened value) and the
                                # config-base fallback mis-paired regs.
                                if t3dst not in PIN or \
                                        wdst not in PIN or \
                                        t3dst == wdst:
                                    raise G.Stop(f"wsf-reg:{t3dst}/{wdst}")
                                nm = f"SP_{fam.split('_')[-1]}_WS{wdst}B{t3dst}"
                                df = (f"#define {nm}(off, v) __asm__ volatile("
                                      f"\"dsll32 ${wdst},%0,{sh}"
                                      f"\\n\\tdsra32 ${wdst},${wdst},{sh}"
                                      f"\\n\\tlui ${t3dst},0x7000"
                                      f"\\n\\tsw ${wdst},\" #off \"(${t3dst})\" "
                                      f":: \"r\"(v) : \"${t3dst}\", \"${wdst}\")")
                                ctx.gp_def(nm, df)
                                emit(f"{nm}({foff(t4[1][1])}, {le[2]});")
                            else:
                                # absolute-global store: pin BOTH the base
                                # register and the hi immediate; widen
                                # scratch stays in the pair's own dst
                                # (single-reg variants clobbered the
                                # widened value with the base lui)
                                if t3dst not in PIN:
                                    raise G.Stop(f"abs-store-base:{t3dst}")
                                nm, df = abs_ws_macro_def(
                                    "w8" if sh in ("0x18", "24") else "w16",
                                    t3dst, wdst)
                                ctx.gp_def(nm, df)
                                emit(f"{nm}({'0x%X' % t3imm}, {foff(t4[1][1])}, {le[2]});")
                            k += 5
                            continue
                    base_e = env.get(dst)
                    sp = base_e[3] if base_e else None
                    t2w = G.toks_of(insns[k + 1])
                    wdst = G.rname(t2w[0][1]) if t2w else dst
                    # chain2 / abs fused loads fire for ANY consumer
                    # (Addendum 22): the pair's dest is known, so the
                    # widened value never needs an SP_w plain-var temp.
                    if sp and sp[0] == "chain2":
                        _, k2m, kB, kD, kch, koff = sp
                        if (wdst not in PIN
                                or kB not in PIN
                                or kD not in PIN):
                            raise G.Stop(f"chain2-reg:{kB}/{kD}/{wdst}")
                        kind = "lbw" if k2m == "lb" else "lhw"
                        nm, df = chain2_macro_def(kind, kB, kD, wdst)
                        ctx.gp_def(nm, df)
                        env[wdst] = ("val", "s32",
                                     f"{nm}(0x{kch:X}, {foff(koff)})", None)
                        if wdst != dst:
                            env.pop(dst, None)
                        k += 3
                        continue
                    if sp and sp[0] == "abs":
                        _, k2m, kB, kD, khi, koff = sp
                        if (wdst not in PIN
                                or kB not in PIN
                                or kD not in PIN):
                            raise G.Stop(f"absf-reg:{kB}/{kD}/{wdst}")
                        nm, df = abs_fused_macro_def(k2m, kB, kD, wdst,
                                                     khi, koff)
                        ctx.gp_def(nm, df)
                        env[wdst] = ("val", "s32", nm, None)
                        if wdst != dst:
                            env.pop(dst, None)
                        k += 3
                        continue
                    nxt = insns[k + 3] if k + 3 < n else None
                    if (dst not in ARG_REGS and nxt is not None
                            and nxt.mnemonic in ("andi", "ori", "xori",
                                                 "sll", "sra", "srl",
                                                 "addiu", "slt")):
                        fused = "SP_LBW" if m == "lb" else "SP_LHW"
                        mm2 = (re.match(r"^SP_LB0?\(0x([0-9A-F]+)", base_e[2])
                               if base_e else None)
                        if not mm2:
                            # Addendum 37: tied-atom loads fall through to
                            # the generic pair path — SP_W8TO on the atom
                            # emits the SAME dsll32/dsra32 pair; the old
                            # text re-fusion is legacy (pre-atom era) and
                            # its hard Stop blocked ~374x3 candidates.
                            pass
                        else:
                            ch2 = int(mm2.group(1), 16)
                            env[dst] = ("val", "s32",
                                        f"{fused}(0x{ch2:X}, {foff(off)})", None)
                            k += 3
                            continue
                    # The widen pair may be SPLIT: dsll32 $wdst,$dst,0x10
                    # writes a different register than the load's destination.
                    # Register the widened value under the pair's real dest.
                    t2 = G.toks_of(insns[k + 1])
                    wdst = G.rname(t2[0][1]) if t2 else dst
                    wpair(wdst, dst, sh)
                    k += 3
                    continue
            k += 1
            continue

        if m == "dsll32" and k + 1 < n and insns[k + 1].mnemonic == "dsra32":
            wpair(G.rname(t[0][1]), G.rname(t[1][1]),
                  i.op_str.split(",")[-1].strip())
            k += 2
            continue

        if m == "addiu" and len(t) >= 3 and G.rname(t[0][1]) == 29 \
                and G.rname(t[1][1]) == 29:
            v = t[2][1]
            if G.s16(v if isinstance(v, int) else int(v, 0)) > 0:
                # Addendum 79: SHEPI_MODE=gcc = the gcc-owned epilogue
                # model — skip the raw block AND the marker; gcc's own
                # restore (from the return; points) is the match.
                # Addendum DEAD-RAW-EP: an addiu $sp immediately before a
                # jr $ra is the interior return's own frame deallocate —
                # the original restores $ra there too, so gcc's own
                # `return;` epilogue (ld ra / addiu / jr) IS the match;
                # the raw block + #SHEPI strip would delete the ld.  The
                # pre-return run ends at the addiu (the jr lives outside
                # it), so structure_local flags the site via CTX.iret_ep.
                if os.environ.get("SHEPI_MODE") == "gcc" \
                        or getattr(ctx, "iret_ep", False):
                    k += 1
                    continue
                # Addendum 77: shared-epilogue restore, emitted as raw
                # bytes at its position — the original restores the
                # frame MID-function (shared exit block); gcc's own tail
                # restore is dropped via the #SHEPI marker.
                ctx.shepi = True
                w = struct.unpack("<I", i.bytes[:4])[0]
                emit(f'__asm__ volatile(".word 0x{w:08X}");')
                k += 1
                continue

        if m in ("div", "divu", "mult", "multu") and len(t) >= 2:
            # Addendum 72: pending div/mult — capstone prints the rd=$0
            # form as 2 operands; the 3-operand form starts with zero.
            if len(t) == 3 and t[0][1] == "zero":
                pend_div = (m, G.rname(t[1][1]), G.rname(t[2][1]))
            elif len(t) == 2:
                pend_div = (m, G.rname(t[0][1]), G.rname(t[1][1]))
            else:
                pend_div = None
            k += 1
            continue

        if m in ("mflo", "mfhi") and len(t) == 1 and pend_div is not None:
            # Addendum 72: pinned division macro — div always writes
            # HI/LO pairs the C compiler models as / and %, but plain C
            # lets gcc add its own trap check; the asm is byte-exact by
            # construction.
            dop, da, db = pend_div
            dst = G.rname(t[0][1])
            if dst not in PIN or da not in PIN or db not in PIN:
                raise G.Stop(f"div-reg:{da}/{db}/{dst}")
            ea = env.get(da)
            eb = env.get(db)
            if ea is None or eb is None:
                raise G.Stop("div-cold")
            nm = f"SP_{dop.upper()}{'LO' if m == 'mflo' else 'HI'}_T{dst}"
            df = (f"#define {nm}(x, y) ({{ register u32 r "
                  f"asm(\"${dst}\"); __asm__ volatile("
                  f"\"{dop} %1,%2\\n\\t{m} %0\" : \"=r\"(r) "
                  f": \"r\"(x), \"r\"(y)); r; }})")
            ctx.gp_def(nm, df)
            atom = tie_at(dst, f"{nm}({ea[2]}, {eb[2]})")
            env[dst] = ("val", "s32" if dop in ("div", "mult") else "u32",
                        atom, None)
            pend_div = None
            k += 1
            continue

        if m in ("lwl", "swl", "lwr", "swr") and k + 1 < n:
            # Addendum 73: UNALIGNED ACCESS PAIRS — lwl/lwr and swl/swr
            # with the same dst+base and offsets 3 apart are one 4-byte
            # unaligned access; gcc needs the exact pair, so emit a
            # pinned macro replicating both insns in the original order.
            i2 = insns[k + 1]
            if {m, i2.mnemonic} in ({"lwl", "lwr"}, {"swl", "swr"}):
                t2 = G.toks_of(i2)
                d1 = G.rname(t[0][1])
                d2 = G.rname(t2[0][1])

                def _off(tt):
                    v = tt[1][1]
                    if isinstance(v, int):
                        return v
                    return int(v, 0) if v else 0

                o1, b1 = _off(t), G.rname(t[1][2])
                o2, b2 = _off(t2), G.rname(t2[1][2])
                isload = m in ("lwl", "lwr")
                if (d1 == d2 and b1 == b2 and abs(o1 - o2) == 3
                        and b1 in PIN):
                    e = env.get(b1)
                    cfg_b = int(ctx.base[1:])
                    pinned = e is not None and (
                        e[2] == f"SP_r{b1}" or e[2] == ARG_REGS.get(b1)
                        or (b1 == cfg_b and isinstance(e[2], str)
                            and e[2].startswith("SP_L")))
                    if pinned:
                        order = "WL" if m in ("lwl", "swl") else "WR"
                        nm = (f"SP_U{'L' if isload else 'S'}{order}"
                              f"_T{d1}_{b1}")
                        if isload:
                            df = (f"#define {nm}(a, b) ({{ register u32 r "
                                  f"asm(\"${d1}\"); __asm__ volatile("
                                  f"\"{m} %0,%1(${b1})\\n\\t"
                                  f"{i2.mnemonic} %0,%2(${b1})\" : "
                                  f"\"=r\"(r) : \"n\"(a), \"n\"(b)); r; }})")
                            ctx.gp_def(nm, df)
                            atom = tie_at(d1, f"{nm}({o1}, {o2})")
                            env[d1] = ("val", "u32", atom, None)
                        else:
                            se = env.get(d1)
                            if se is None:
                                if d1 in ARG_REGS:
                                    declare_arg(d1)
                                    E = ARG_REGS[d1]
                                else:
                                    raise G.Stop(
                                        f"uacc-cold@{i.address:08X}")
                            else:
                                E = tie_at(d1, se[2])
                            df = (f"#define {nm}(v, a, b) __asm__ "
                                  f"volatile(\"{m} %0,%1(${b1})\\n\\t"
                                  f"{i2.mnemonic} %0,%2(${b1})\" :: "
                                  f"\"r\"(v), \"n\"(a), \"n\"(b) : "
                                  f"\"memory\")")
                            ctx.gp_def(nm, df)
                            emit(f"{nm}({E}, {o1}, {o2});")
                        k += 2
                        continue

        if m == "dsll32" and k + 1 < n \
                and insns[k + 1].mnemonic == "dsrl32":
            # Addendum 68: EXTRACT pairs — dsll32 K; dsrl32 K = a low-N-bit
            # mask (33 census sites: K=8 -> 0xFFFFFF, K=0xf -> 0x1FFFF).
            # Pinned macro, same discipline as the W8TO/W16TO conversions.
            t2 = G.toks_of(insns[k + 1])
            k1 = t[2][1] if t[2][0] == "i" else None
            k2 = t2[2][1] if t2[2][0] == "i" else None
            xd = G.rname(t[0][1])
            xs = G.rname(t[1][1])
            if (xd in PIN and xs in PIN and k1 is not None
                    and k2 is not None and int(k1, 0) == int(k2, 0)):
                e = env.get(xs)
                if e is None:
                    if os.environ.get("WDBG"):
                        print(f"WDBG {va:08X} xtr-orphan src=${xs} "
                              f"insn={i.address:08X}", flush=True)
                    raise G.Stop("widen-orphan")
                nm = f"SP_XTR_T{xd}"
                df = (f"#define {nm}(v, a, b) ({{ register u32 r "
                      f"asm(\"${xd}\"); __asm__ volatile("
                      f"\"dsll32 %0,%1,%2\\n\\tdsrl32 %0,%0,%3\" : "
                      f"\"=r\"(r) : \"r\"(v), \"n\"(a), \"n\"(b)); r; }})")
                ctx.gp_def(nm, df)
                atom = tie_at(xd, f"{nm}({e[2]}, {int(k1, 0)}, "
                                  f"{int(k2, 0)})")
                env[xd] = ("val", "u32", atom, None)
                k += 2
                continue

        if m in ("addiu", "addu", "add", "subu", "sub", "andi", "ori", "xori",
                 "and", "or", "xor", "sll", "sra", "srl", "srlv", "negu", "not",
                 "sllv", "slt", "slti", "sltu", "sltiu"):
            dst = G.rname(t[0][1])
            src = G.rname(t[1][1]) if t[1][0] == "r" else None
            if src == 0:
                src = None
            if src is None and t[1][0] == "r" and G.rname(t[1][1]) == 0 \
                    and len(t) >= 3 and m in ("ori", "xori", "andi"):
                # Addendum 87: ori/xori/andi with a $zero source = a
                # constant materialization (the LI form for 32-bit
                # values; ALUDBG: 'cold src=$None' was this whole class
                # — 15x2).  Pinned li-variant, zero-extended immediate.
                imm = int(t[2][1], 0)
                if dst in PIN:
                    decl = f"register u32 SP_r{dst} asm(\"${dst}\");"
                    if decl not in ctx.decls \
                            and "    " + decl not in ctx.decls:
                        ctx.decls.append("    " + decl)
                    nm = f"SP_{m.upper()}Z_T{dst}"
                    df = (f"#define {nm}(i) ({{ register u32 r "
                          f"asm(\"${dst}\"); __asm__ volatile("
                          f"\"{m} %0,$0,%1\" : \"=r\"(r) "
                          f": \"n\"(i)); r; }})")
                    ctx.gp_def(nm, df)
                    atom = tie_at(dst, f"{nm}({imm})")
                    env[dst] = ("val", "u32", atom, None)
                else:
                    setreg(dst, ("val", "u32", str(imm), None))
                k += 1
                continue
            if src is None and m == "addiu" and t[1][1] == "zero":
                imm = int(t[2][1], 0)
                if imm >= 0x8000:
                    imm -= 0x10000
                if dst in PIN:
                    # pinned constant materialization (the original's li
                    # register is visible; gcc would otherwise pick).
                    # Tied AT ITS POSITION (Addendum 29): the original's
                    # li runs before following chain loads.
                    nm, df = li_t_macro_def(dst)
                    ctx.gp_def(nm, df)
                    atom = tie_at(dst, f"{nm}({imm})")
                    env[dst] = ("val", "u32", atom, None)
                else:
                    setreg(dst, ("val", "u32", str(imm), None))
                k += 1
                continue
            e = env.get(src) if src is not None else None
            if e is None and src is not None and src in ARG_REGS:
                # Addendum 76: a cold a0-a3 source is an incoming
                # parameter (same treatment the store path already
                # has) — declare it and proceed.
                declare_arg(src)
                e = ("val", "u32", ARG_REGS[src], None)
            if e is None and src is not None and src in PIN:
                # Addendum 83: a cold pinned source (pre-region value —
                # the if-join merge dropped it) reads the caller/pre-
                # region state via an uninitialized pinned atom — the
                # same technique A82 proved for conditions.  Uninit for
                # s-regs, ARGS via declare_arg above.
                atom = f"SP_r{src}"
                line = f'register u32 {atom} asm("${src}");'
                if line not in CTX.decls:
                    CTX.decls.append(line)
                e = ("val", "u32", atom, None)
            if e is None and src == 29:
                # Addendum 88: addiu FROM $sp — frame-pointer address
                # arithmetic (ALUDBG: cold src=$29).  Bind $sp as a
                # read-only register-asm var; gcc emits addiu $d,$sp,imm
                # byte-exactly (its own frame addressing uses $29 too,
                # read-only conflict-free).
                line = 'register u32 SP_rsp asm("$29");'
                if line not in CTX.decls:
                    CTX.decls.append(line)
                e = ("val", "u32", "SP_rsp", None)
            if e is None:
                if os.environ.get("ALUDBG"):
                    print(f"ALUDBG cold src=${src} op={m} "
                          f"insn={i.address:08X} env-regs="
                          f"{sorted(env.keys())}", flush=True)
                raise G.Stop("alu-cold:" + m)
            E = e[2]
            imm = None
            if len(t) == 3 and t[2][0] == "i":
                imm = int(t[2][1], 0)
                if m not in ("andi", "ori", "xori") and imm >= 0x8000:
                    imm -= 0x10000
            if e[1] == "hi" and m == "addiu" and imm is not None:
                if dst in PIN:
                    nm, df = addr_t_macro_def(dst)
                    ctx.gp_def(nm, df)
                    atom = tie_at(dst, f"{nm}(0x{int(E):X}, {imm & 0xFFFF})")
                    env[dst] = ("val", "u32", atom, None)
                else:
                    setreg(dst, ("val", "u32",
                                 f"SP_ADDR(0x{int(E):X}, {foff(imm)})", None))
            elif m == "addiu" and imm is not None:
                if dst in PIN:
                    nm, df = alu_t_macro_def("addiu", dst)
                    ctx.gp_def(nm, df)
                    atom = tie_at(dst, f"{nm}({E}, {imm})")
                    env[dst] = ("val", "u32", atom, None)
                else:
                    setreg(dst, ("val", "u32",
                                 f"SP_ADDIU({E}, {foff(imm)})", None))
            elif m in ("addiu", "addu", "add") and imm is None:
                e2 = env.get(G.rname(t[2][1]))
                if e2 is None:
                    raise G.Stop("add-reg-cold")
                # hi-kind operand = a lui'd constant: emit the pinned
                # materialize+addu pair (constant into ITS OWN register,
                # plain addu — the fold made gcc use $at + daddu)
                if (e2[1] == "hi" or e[1] == "hi") and \
                        dst in PIN:
                    hi_e, other = (e2, E) if e2[1] == "hi" else (e, e2[2])
                    H = hi_e[3]
                    if H is not None and H in PIN:
                        hi_first = (hi_e is e)
                        nm, df = hi_addu_macro_def(dst, H, hi_first)
                        ctx.gp_def(nm, df)
                        setreg(dst, ("val", "u32",
                                     f"{nm}({hi_e[2]}, {other})", None))
                        k += 1
                        continue
                E2n = (f"((u32)({e2[2]}) << 16)" if e2[1] == "hi"
                       else e2[2])
                En = (f"((u32)({E}) << 16)" if e[1] == "hi" else E)
                if dst in PIN:
                    nm, df = alu_t_macro_def("addu", dst, two=True)
                    ctx.gp_def(nm, df)
                    setreg(dst, ("val", "u32",
                                 f"{nm}({En}, {E2n})", None))
                else:
                    setreg(dst, ("val", "u32", f"({En} + {E2n})", None))
            elif m in ("subu", "sub"):
                if imm is None:
                    # reg-reg sub (Addendum 42): the imm path only fits
                    # the immediate form; subu $d,$s,$2 needs the two-form
                    e2 = env.get(G.rname(t[2][1]))
                    if e2 is None:
                        raise G.Stop("alu2-cold")
                    # Addendum HI-ALU: a lui'd hi operand is already materialized
                    # in its own pinned register — reference the ATOM, matching the
                    # original's register-reuse encoding.
                    E1 = (f"SP_r{e[3]}" if e[1] == "hi" and e[3] in PIN else E)
                    E2 = (f"SP_r{e2[3]}" if e2[1] == "hi" and e2[3] in PIN
                          else e2[2])
                    if dst in PIN:
                        nm, df = alu_t_macro_def("subu", dst, two=True)
                        ctx.gp_def(nm, df)
                        setreg(dst, ("val", "u32",
                                     f"{nm}({E1}, {E2})", None))
                    else:
                        setreg(dst, ("val", "u32",
                                     f"({E1} - ({E2}))", None))
                elif dst in PIN:
                    nm, df = alu_t_macro_def("subu", dst)
                    ctx.gp_def(nm, df)
                    setreg(dst, ("val", "u32", f"{nm}({E}, {imm})", None))
                else:
                    setreg(dst, ("val", "u32", f"({E} - {imm})", None))
            elif m in ("andi", "and"):
                if imm is None:
                    e2 = env.get(G.rname(t[2][1]))
                    if e2 is None:
                        raise G.Stop("alu2-cold")
                    # Addendum HI-ALU: a lui'd hi operand is already materialized
                    # in its own pinned register — reference the ATOM, matching the
                    # original's register-reuse encoding.
                    E1 = (f"SP_r{e[3]}" if e[1] == "hi" and e[3] in PIN else E)
                    E2 = (f"SP_r{e2[3]}" if e2[1] == "hi" and e2[3] in PIN
                          else e2[2])
                    # Addendum 40: pinned reg-reg and
                    if dst in PIN:
                        nm, df = alu_t_macro_def("and", dst, two=True)
                        ctx.gp_def(nm, df)
                        setreg(dst, ("val", "u32",
                                     f"{nm}({E1}, {E2})", None))
                    else:
                        setreg(dst, ("val", "u32", f"({E} & {e2[2]})", None))
                else:
                    if e[1] == "hi":
                        E = f"((u32)({E}) << 16)"
                    hreg = e[3] if e[1] == "hi" else None
                    if hreg is not None and hreg in PIN \
                            and dst in PIN:
                        nm, df = hi_op_macro_def("andi", dst, hreg)
                        ctx.gp_def(nm, df)
                        setreg(dst, ("val", "u32",
                                     f"{nm}({int(e[2])}, {imm})", None))
                    elif dst in PIN:
                        nm, df = alu_t_macro_def("andi", dst)
                        ctx.gp_def(nm, df)
                        setreg(dst, ("val", "u32", f"{nm}({E}, {imm})", None))
                    else:
                        setreg(dst, ("val", "u32", f"SP_ANDI({E}, {'0x%X' % imm})", None))
            elif m in ("ori", "or"):
                if imm is None:
                    e2 = env.get(G.rname(t[2][1]))
                    if e2 is None:
                        raise G.Stop("alu2-cold")
                    # Addendum HI-ALU: a lui'd hi operand is already materialized
                    # in its own pinned register — reference the ATOM, matching the
                    # original's register-reuse encoding.
                    E1 = (f"SP_r{e[3]}" if e[1] == "hi" and e[3] in PIN else E)
                    E2 = (f"SP_r{e2[3]}" if e2[1] == "hi" and e2[3] in PIN
                          else e2[2])
                    # Addendum 40: pinned reg-reg or
                    if dst in PIN:
                        nm, df = alu_t_macro_def("or", dst, two=True)
                        ctx.gp_def(nm, df)
                        setreg(dst, ("val", "u32",
                                     f"{nm}({E1}, {E2})", None))
                    else:
                        setreg(dst, ("val", "u32", f"({E} | {e2[2]})", None))
                else:
                    if e[1] == "hi":
                        # lui'd hi + ori: C ((u32)hi << 16) folds to the
                        # constant, gcc materializes it with lui (matching
                        # the original's lui/ori pair)
                        E = f"((u32)({E}) << 16)"
                    hreg = e[3] if e[1] == "hi" else None
                    if hreg is not None and hreg in PIN \
                            and dst in PIN:
                        nm, df = hi_op_macro_def("ori", dst, hreg)
                        ctx.gp_def(nm, df)
                        setreg(dst, ("val", "u32",
                                     f"{nm}({int(e[2])}, {imm})", None))
                    elif dst in PIN:
                        nm, df = alu_t_macro_def("ori", dst)
                        ctx.gp_def(nm, df)
                        setreg(dst, ("val", "u32", f"{nm}({E}, {imm})", None))
                    else:
                        setreg(dst, ("val", "u32", f"SP_ORI({E}, {'0x%X' % imm})", None))
            elif m in ("xori", "xor"):
                if imm is None:
                    e2 = env.get(G.rname(t[2][1]))
                    if e2 is None:
                        raise G.Stop("alu2-cold")
                    # Addendum HI-ALU: a lui'd hi operand is already materialized
                    # in its own pinned register — reference the ATOM, matching the
                    # original's register-reuse encoding.
                    E1 = (f"SP_r{e[3]}" if e[1] == "hi" and e[3] in PIN else E)
                    E2 = (f"SP_r{e2[3]}" if e2[1] == "hi" and e2[3] in PIN
                          else e2[2])
                    # Addendum 40: pinned reg-reg xor
                    if dst in PIN:
                        nm, df = alu_t_macro_def("xor", dst, two=True)
                        ctx.gp_def(nm, df)
                        setreg(dst, ("val", "u32",
                                     f"{nm}({E1}, {E2})", None))
                    else:
                        setreg(dst, ("val", "u32", f"({E} ^ {e2[2]})", None))
                else:
                    if e[1] == "hi":
                        E = f"((u32)({E}) << 16)"
                    hreg = e[3] if e[1] == "hi" else None
                    if hreg is not None and hreg in PIN \
                            and dst in PIN:
                        nm, df = hi_op_macro_def("xori", dst, hreg)
                        ctx.gp_def(nm, df)
                        setreg(dst, ("val", "u32",
                                     f"{nm}({int(e[2])}, {imm})", None))
                    elif dst in PIN:
                        nm, df = alu_t_macro_def("xori", dst)
                        ctx.gp_def(nm, df)
                        setreg(dst, ("val", "u32", f"{nm}({E}, {imm})", None))
                    else:
                        setreg(dst, ("val", "u32", f"SP_XORI({E}, {'0x%X' % imm})", None))
            elif m == "sll":
                if dst in PIN:
                    nm, df = alu_t_macro_def("sll", dst)
                    ctx.gp_def(nm, df)
                    setreg(dst, ("val", "u32", f"{nm}({E}, {imm})", None))
                else:
                    setreg(dst, ("val", "u32", f"SP_SLL({E}, {'0x%X' % imm})", None))
            elif m in ("sra", "srl"):
                sop = "sra" if m == "sra" else "srl"
                if dst in PIN:
                    nm, df = alu_t_macro_def(sop, dst)
                    ctx.gp_def(nm, df)
                    setreg(dst, ("val", "u32", f"{nm}({E}, {imm})", None))
                elif sop == "srl":
                    setreg(dst, ("val", "u32", f"SP_SRL({E}, {'0x%X' % imm})", None))
                else:
                    setreg(dst, ("val", "u32", f"SP_SRA({E}, {'0x%X' % imm})", None))
            elif m == "not":
                # Addendum 48/52: nor-based not.  Plain C (~x) lets gcc
                # pick the operand order of the nor (nor $d,$0,$s vs the
                # original's nor $d,$s,$0 — a 1-byte diff); pin it.
                if dst in PIN:
                    nm = f"SP_NOT2_T{dst}"
                    df = (f"#define {nm}(a) ({{ register u32 r asm(\"${dst}\"); "
                          f"__asm__ volatile(\"nor %0,%1,$0\" : \"=r\"(r) "
                          f": \"r\"(a)); r; }})")
                    ctx.gp_def(nm, df)
                    setreg(dst, ("val", "u32", f"{nm}({E})", None))
                else:
                    setreg(dst, ("val", "u32", f"(~({E}))", None))
            elif m == "negu":
                # negu $d,$s = 0 - $s; C unary minus on the u32 expr makes
                # gcc emit subu $d,$zero,$s (the negu opcode).  Addendum
                # 57: plain C floats across volatile ties — the original
                # negates an OLDER register value BEFORE a new chain load
                # overwrites it; gcc evaluated the neg after the chain
                # tie and consumed the wrong value (0029E910 class,
                # 22B: [subu $3,$0,$2; chain] became [chain; subu]).
                # Pin as a tied macro for pinned dsts.
                if dst in PIN:
                    nm = f"SP_NEGU_T{dst}"
                    df = (f"#define {nm}(a) ({{ register u32 r asm(\"${dst}\"); "
                          f"__asm__ volatile(\"subu %0,$0,%1\" : \"=r\"(r) "
                          f": \"r\"(a)); r; }})")
                    ctx.gp_def(nm, df)
                    setreg(dst, ("val", "u32", f"{nm}({E})", None))
                else:
                    setreg(dst, ("val", "u32", f"(-({E}))", None))
            elif m == "sllv":
                # variable shift: both operands must be live
                e2 = env.get(G.rname(t[2][1]))
                if e2 is None:
                    raise G.Stop("sllv-cold")
                # Addendum 40: pinned for pinned dsts (gcc picks its own
                # regs from a plain C shift — the original's sllv dst is
                # visible; 00253580 class)
                if dst in PIN:
                    nm, df = alu_t_macro_def("sllv", dst, two=True)
                    ctx.gp_def(nm, df)
                    setreg(dst, ("val", "u32", f"{nm}({E}, {e2[2]})", None))
                else:
                    setreg(dst, ("val", "u32", f"({E} << {e2[2]})", None))
            elif m in ("srlv", "srav"):
                # Addendum 81: variable right shifts (3 census sites) —
                # same discipline as sllv: pinned T-macro for pinned dsts,
                # plain C otherwise (srav is >> on the signed view; srlv
                # is >> on the u32 view — gcc's plain C emits srlv/srav
                # per the C type of E).
                e2 = env.get(G.rname(t[2][1]))
                if e2 is None:
                    raise G.Stop("srlv-cold")
                if dst in PIN:
                    nm, df = alu_t_macro_def(m, dst, two=True)
                    ctx.gp_def(nm, df)
                    setreg(dst, ("val", "u32", f"{nm}({E}, {e2[2]})", None))
                else:
                    setreg(dst, ("val", "u32", f"({E} >> {e2[2]})", None))
            elif m in ("slt", "slti"):
                # Addendum 39: unsigned/signed compares — pinned T-macros
                # (gcc would otherwise reorder the compare with its inputs)
                cop = "slt"
                if imm is not None:
                    if dst in PIN:
                        nm, df = alu_t_macro_def(cop, dst)
                        ctx.gp_def(nm, df)
                        setreg(dst, ("val", "u32", f"{nm}({E}, {imm})", None))
                    elif dst == 1:
                        # Addendum 54: the original's compiler materializes
                        # an if-only compare result in $at; plain C lets
                        # gcc pick the operand's register instead
                        # (0025BBC0: sltu $1,$2,$3 vs our sltu $2,$2,$3).
                        # $at works as a register-asm var on 2.96+2.95.3.
                        nm, df = alu_t_macro_def(cop, dst)
                        ctx.gp_def(nm, df)
                        setreg(dst, ("val", "u32", f"{nm}({E}, {imm})", None))
                    else:
                        setreg(dst, ("val", "u32",
                                     f"(u32)((s32)({E}) < {imm})", None))
                else:
                    e2 = env.get(G.rname(t[2][1]))
                    if e2 is None:
                        raise G.Stop("slt-cold")
                    if dst in PIN or dst == 1:
                        nm, df = alu_t_macro_def(cop, dst, two=True)
                        ctx.gp_def(nm, df)
                        setreg(dst, ("val", "u32",
                                     f"{nm}({E}, {e2[2]})", None))
                    else:
                        setreg(dst, ("val", "u32",
                                     f"(u32)((s32)({E}) < ({e2[2]}))", None))
            elif m in ("sltu", "sltiu"):
                cop = "sltu"
                if imm is not None:
                    if dst in PIN:
                        nm, df = alu_t_macro_def("sltiu", dst)
                        ctx.gp_def(nm, df)
                        setreg(dst, ("val", "u32", f"{nm}({E}, {imm})", None))
                    elif dst == 1:
                        nm, df = alu_t_macro_def("sltiu", dst)
                        ctx.gp_def(nm, df)
                        setreg(dst, ("val", "u32", f"{nm}({E}, {imm})", None))
                    else:
                        setreg(dst, ("val", "u32",
                                     f"(u32)(({E}) < {imm})", None))
                else:
                    e2 = env.get(G.rname(t[2][1]))
                    if e2 is None:
                        raise G.Stop("sltu-cold")
                    if dst in PIN or dst == 1:
                        nm, df = alu_t_macro_def(cop, dst, two=True)
                        ctx.gp_def(nm, df)
                        setreg(dst, ("val", "u32",
                                     f"{nm}({E}, {e2[2]})", None))
                    else:
                        setreg(dst, ("val", "u32",
                                     f"(u32)(({E}) < ({e2[2]}))", None))
            else:
                raise G.Stop("alu:" + m)
            k += 1
            continue

        if m == "move":
            dst = G.rname(t[0][1])
            src = G.rname(t[1][1])
            # Addendum MOVE-FORM: capstone prints or/addu/daddu $d,$s(,$s)
            # all as `move`, but the corpus uses all three encodings — pin
            # the exact opcode from the raw word so gcc reproduces it.
            w = struct.unpack("<I", i.bytes[:4])[0] \
                if len(i.bytes) >= 4 else 0
            opname = {0x25: "or", 0x21: "addu", 0x2D: "daddu"}.get(w & 0x3F)
            if opname is not None and (dst in PIN or dst in ARG_REGS):
                if dst in ARG_REGS:
                    declare_arg(dst)
                if src == 0:
                    nm = f"SP_MV{opname.upper()}_T{dst}"
                    # gcc 2.96 (C89) rejects a zero-arg macro INVOCATION
                    # ("parse error before ')'") — give it a dummy param.
                    df = (f"#define {nm}(z_) ({{ register u32 r "
                          f"asm(\"${dst}\"); __asm__ volatile("
                          f"\"{opname} %0,$0,$0\" : \"=r\"(r)); r; }})")
                    ctx.gp_def(nm, df)
                    atom = tie_at(dst, f"{nm}(0)")
                    env[dst] = ("val", "u32", atom, None)
                else:
                    se = env.get(src)
                    if se is None and src in ARG_REGS:
                        declare_arg(src)
                        se = ("val", "u32", ARG_REGS[src], None)
                    if se is None:
                        raise G.Stop("move-cold")
                    nm = f"SP_MV{opname.upper()}_T{dst}"
                    # capstone prints or/addu/daddu with ONE zero source as
                    # `move` — the raw word's rs/rt fields decide which
                    # operand is $zero; a 2-operand asm form (`op %0,%1`)
                    # implies rs=%0 and gcc emits the WRONG register pair
                    # (daddu $a0,$a0,$s0 instead of daddu $a0,$s0,$zero).
                    # Emit the exact 3-operand form with the zero in its
                    # original position.
                    _rs = (w >> 21) & 31
                    if _rs == 0:
                        df = (f"#define {nm}(v) ({{ register u32 r "
                              f"asm(\"${dst}\"); __asm__ volatile("
                              f"\"{opname} %0,$0,%1\" : \"=r\"(r) "
                              f": \"r\"(v)); r; }})")
                    else:
                        df = (f"#define {nm}(v) ({{ register u32 r "
                              f"asm(\"${dst}\"); __asm__ volatile("
                              f"\"{opname} %0,%1,$0\" : \"=r\"(r) "
                              f": \"r\"(v)); r; }})")
                    ctx.gp_def(nm, df)
                    atom = tie_at(dst, f"{nm}({se[2]})")
                    env[dst] = ("val", "u32", atom, None)
                k += 1
                continue
            if src == 0:
                setreg(dst, ("val", "u32", "0", None))
            elif src in env:
                setreg(dst, env[src])
            else:
                raise G.Stop("move-cold")
            k += 1
            continue

        if m in ("sw", "sq", "sb", "sh"):
            # Addendum 84: sq added (late-save pool — see the load hook).
            srcreg = t[0][1]
            off, basereg = t[1][1], G.rname(t[1][2])
            if basereg == 29:
                # Addendum 62: body spill STORE into the frame ($sp base).
                # The value must sit in the ORIGINAL's register when the
                # asm executes: already-pinned atoms pass through, plain
                # values are materialized via tie_at at this position.
                srcreg_n = G.rname(srcreg)
                if srcreg_n == 0:
                    emit(f'__asm__ volatile("{m} $0,{foff(off)}($sp)" '
                         f':: : "memory");')
                else:
                    se = env.get(srcreg_n)
                    if se is None:
                        if srcreg_n in ARG_REGS:
                            declare_arg(srcreg_n)
                            E = ARG_REGS[srcreg_n]
                        else:
                            # Addendum SPILL-COLD: cold source register whose
                            # value isn't tracked by env (pre-region value,
                            # e.g. an sq/sw save of $tN/$sN whose value was
                            # set before the region).  Declare it as a
                            # pinned register-asm var so gcc uses the
                            # original register at this position — mirrors
                            # the ALU cold-pinned handling (line ~1776).
                            atom = f"SP_r{srcreg_n}"
                            line = (f'register u32 {atom} asm("${srcreg_n}");')
                            if line not in CTX.decls:
                                CTX.decls.append(line)
                            E = atom
                    elif se[2] == f"SP_r{srcreg_n}":
                        E = se[2]          # already pinned home
                    elif se[1] == "u32" and isinstance(se[2], str) \
                            and se[2] in ARG_REGS.values():
                        E = se[2]          # arg atom home
                    else:
                        E = tie_at(srcreg_n, se[2])
                    emit(f'__asm__ volatile("{m} %0,{foff(off)}($sp)" '
                         f':: "r"({E}) : "memory");')
                k += 1
                continue
            base = env.get(basereg)
            if base is None or base[1] not in ("chain", "sp", "hi", "u32"):
                raise G.Stop(f"store-base@{i.address:08X}:{m}:{basereg}:{off:#x}")
            if srcreg == "zero":
                if base[1] == "hi":
                    emit(f"SP_SW0_ABS_R{basereg}({'0x%X' % int(base[2])}, {foff(off)});")
                    k += 1
                    continue
                if base[1] == "sp":
                    raise G.Stop(f"sp-store@{i.address:08X}:{m}:{off:#x}")
                if base[1] == "u32":
                    # Zero store THROUGH A LOADED POINTER (Addendum 30):
                    # was rendered as a chain SP_SW0 — wrong base (the
                    # original stores off the loaded pointer, no lui).
                    if basereg not in PIN:
                        raise G.Stop(f"ptr-store-base:{basereg}")
                    pnm, pdf = zptr_store_macro_def(m, basereg)
                    ctx.gp_def(pnm, pdf)
                    emit(f"{pnm}({base[2]}, {foff(off)});")
                    k += 1
                    continue
                # Addendum 30: per-site at the ORIGINAL's width (sb/sh zero
                # stores were rendered as the word form)
                znm, zdf = zstore_macro_def(m, basereg)
                ctx.gp_def(znm, zdf)
                emit(f"{znm}({foff(off)});")
                k += 1
                continue
            se = env.get(G.rname(srcreg))
            if se is None:
                rn = G.rname(srcreg)
                if rn in ARG_REGS:
                    E = param_of(rn)
                    kind = "arg"       # cold incoming argument; not a wraw value
                else:
                    raise G.Stop(f"store-cold-val@{i.address:08X}:{m}:src=${srcreg}:base={basereg}:{off:#x}")
            else:
                E = se[2]
                kind = se[1]
            if kind == "hi":
                # a lui'd constant used DIRECTLY as a value: a pinned-home
                # hi was materialized at its lui's position (Addendum
                # 30/34) — use that register; otherwise fold so gcc
                # materializes it
                if se is not None and (se[3] in ARG_REGS or se[3] in PIN):
                    E = (ARG_REGS[se[3]] if se[3] in ARG_REGS
                         else f"SP_r{se[3]}")
                else:
                    E = f"((u32)({E}) << 16)"
            direct = base[2] == "SP"
            if base[1] == "hi":
                # Absolute-global store: base register holds a lui'd hi.
                # Per-site pinned macro (register + hi from the original).
                fam = {"sw": "SP_SW_ABS", "sb": "SP_SB_ABS",
                       "sh": "SP_SH_ABS"}[m]
                emit(f"{fam}_R{basereg}({'0x%X' % int(base[2])}, {foff(off)}, {E});")
                k += 1
                continue
            if base[1] == "u32":
                # Store through a pointer VALUE (p = *g_pStruct; p->f = x):
                # pin the pointer to the original's register, store off it;
                # the VALUE's pinned register initializes first (insn order)
                if basereg not in PIN:
                    raise G.Stop(f"ptr-store-base:{basereg}")
                srcreg2 = G.rname(srcreg)
                v = srcreg2 if srcreg2 in PIN else None
                nm, df = ptr_store_macro(m, basereg, v)
                ctx.gp_def(nm, df)
                emit(f"{nm}(({base[2]}), {foff(off)}, {E});")
                k += 1
                continue
            if kind == "wraw":
                macro = "SP_SW_W8" if se[3] == "w8" else "SP_SW_W16"
                emit(f"{macro}({foff(off)}, {E});")
            else:
                # Unified base choice (Addendum 22): the store base must
                # not collide with the value's pinned register — gcc emits
                # the chain lui before the value is consumed otherwise
                # (semantically broken order, 00223940-class).
                vm = (re.search(r"_T(\d)\(", E) or re.search(r"_R(\d)\(", E))
                valreg = int(vm.group(1)) if vm else None
                if valreg is not None and basereg == valreg:
                    basereg2 = 3 if basereg == 2 else 2
                else:
                    basereg2 = basereg
                letter = {"sw": "SW", "sb": "SB", "sh": "SH"}[m]
                if basereg2 in (2, 3):
                    emit(f"SP_{letter}_R{basereg2}({foff(off)}, {E});")
                else:
                    emit(f"{'SP_' + letter + '_D' if direct else 'SP_' + letter}({foff(off)}, {E});")
            k += 1
            continue

        if m == "jal":
            args = [ARG_REGS[rn] for rn in sorted(ARG_REGS) if rn in ctx.used_args]
            nc[0] += 1
            rv = f"SP_rv{nc[0]}"
            acts.append(("mdecl", f"u32 {rv};"))
            acts.append(("mstmt",
                         f"{rv} = func_{int(i.op_str, 0):08X}({', '.join(args)});"))
            env[2] = ("val", "u32", rv, None)
            for rn in ARG_REGS:
                env.pop(rn, None)
            k += 1
            continue

        if m == "jalr":
            r = G.rname(t[-1][1])
            e = env.get(r)
            if e is None or e[1] != "u32":
                raise G.Stop("jalr-target")
            nc[0] += 1
            rv = f"SP_rv{nc[0]}"
            acts.append(("mdecl", f"u32 {rv};"))
            if e[2].isdigit():
                acts.append(("mstmt", f"{rv} = ((u32 (*)())0x{int(e[2], 0):08X})();"))
            else:
                acts.append(("mstmt", f"{rv} = ((u32 (*)())({e[2]}))();"))
            env[2] = ("val", "u32", rv, None)
            k += 1
            continue

        if m in ("beq", "bne", "blez", "bgtz", "bltz", "bgez", "j", "b"):
            raise G.Stop("branch-in-run:" + m)

        raise G.Stop(f"insn:{m}@{i.address:08X}")
    return acts, env


def macro_extract_cond(producer, branch, env, run_acts):
    if branch.mnemonic in ("beq", "bne"):
        # register-compare: BOTH operands come from the branch itself
        # (the producer mechanism does not apply); the comparand is
        # typically a constant materialized by addiu $r,$zero,imm in the
        # same run, which gcc re-emits as li+beq, byte-identical.
        bt = G.toks_of(branch)
        e1 = env.get(G.rname(bt[0][1]))
        e2 = env.get(G.rname(bt[1][1]))
        if (e1 is None or e1[0] != "val" or e2 is None or e2[0] != "val"):
            raise G.Stop("cond-env2")
        kind = "eq" if branch.mnemonic == "beq" else "ne"
        # pin the comparand register when the original used a scratch
        # (gcc otherwise picks its own li register -> nibble diff)
        cr = G.rname(bt[1][1])
        if cr in PIN and cr != G.rname(bt[0][1]):
            return ("mtest2", e1[2], e2[2], kind, cr)
        return ("mtest2", e1[2], e2[2], kind, None)
    # Addendum 55: the tested register is the BRANCH's own rs — the
    # producer (previous insn) is only a heuristic that breaks when the
    # original tests an older value (0024F330: beqz $19 seven insns
    # after andi $19, with five other writes in between — the old path
    # tested the andi $20 result instead: 2-byte beq-register class).
    bt = G.toks_of(branch)
    brs = G.rname(bt[0][1]) if bt and bt[0][0] == "r" else None
    if brs is not None and env.get(brs) is not None \
            and env.get(brs)[0] == "val":
        dst = brs
    elif producer is not None:
        t = G.toks_of(producer)
        if not t or t[0][0] != "r" or len(t) < 2:
            # capstone can yield odd producer decodes (dropped MMI
            # prefixes, unmacroed ops); a clean reject, not a crash
            raise G.Stop("cond-producer-form")
        dst = G.rname(t[0][1])
    else:
        # Addendum 82: branch at the absolute region start — no
        # producer; the branch's own rs is the tested register.
        dst = brs
    opmap = {"beqz": "bool1", "bnez": "bool0", "bgez": "lt0", "bltz": "ge0",
             "blez": "gt0", "bgtz": "le0"}
    kind = opmap.get(branch.mnemonic)
    if kind is None:
        raise G.Stop("cond-branch:" + branch.mnemonic)
    e = env.get(dst)
    if e is None or e[0] != "val":
        # Addendum 82: COLD condition source — a branch at the absolute
        # region start tests a register the caller set (incoming arg or
        # caller-saved state).  Declare the pinned atom uninitialized
        # and test it: the original's first body insn IS the branch, so
        # gcc emits the test directly.
        if dst is None or dst not in PIN:
            raise G.Stop("cond-env")
        atom = ARG_REGS.get(dst) or f"SP_r{dst}"
        line = f'register u32 {atom} asm("${dst}");'
        if line not in CTX.decls:
            CTX.decls.append(line)
            if dst in ARG_REGS:
                CTX.used_args.add(dst)
        return ("mtest", atom, kind)
    return ("mtest", e[2], kind)


def _attach_extepi(segs, words, tag="#EXTEPI"):
    """Addendum EXT-SCRATCH: the exit run carries bogus sq words (the
    ext collision) that gcc will never emit.  Hoist them into a tag
    comment marker placed before the final `return;`; postprocess_s
    splices them into the .s at the position the tag selects."""
    text = tag + ' ' + ','.join('%X' % w for w in words)
    best = [None]     # acts list holding the LAST return;...
    last = [None]     # otherwise the LAST acts list (fall-through exit)

    def walk(ss):
        for seg in ss:
            if seg[0] == "acts":
                last[0] = seg[1]
                for a in seg[1]:
                    if a == ("mstmt", "return;"):
                        best[0] = seg[1]
            elif seg[0] in ("xgoto", "endlbl", "mraw"):
                continue
            else:
                walk(seg[2])
                if seg[3] is not None:
                    walk(seg[3])

    walk(segs)
    a = best[0] if best[0] is not None else last[0]
    if a is None:
        raise G.Stop("extepi-no-acts")
    marker = ("mstmt", '__asm__ volatile("' + text + '");')
    for j, x in enumerate(a):
        if x == ("mstmt", "return;"):
            a.insert(j, marker)
            return
    a.append(marker)


def _attach_dwret(segs, words):
    """Addendum DEAD-RAW: code after an interior return is unreachable C —
    gcc 2.96 deletes unreachable blocks wholesale, so no C encoding (gated
    asm included) can carry it.  Hoist the raw words into a #DWRET comment
    marker placed before the interior `return;`; install_wins2.postprocess_s
    splices them into the .s right after that return's delay slot."""
    text = '#DWRET ' + ','.join('%X' % w for w in words)
    best = [None]

    def walk(ss):
        for seg in ss:
            if seg[0] == "acts":
                for a in seg[1]:
                    if a == ("mstmt", "return;"):
                        best[0] = seg[1]
            elif seg[0] in ("xgoto", "endlbl", "mraw"):
                continue
            else:
                walk(seg[2])
                if seg[3] is not None:
                    walk(seg[3])

    walk(segs)
    if best[0] is None:
        raise G.Stop("dwret-no-return")
    a = best[0]
    for j, x in enumerate(a):
        if x == ("mstmt", "return;"):
            a.insert(j, ("mstmt", '__asm__ volatile("' + text + '");'))
            return


def structure_local(insns, va, size):
    """G.structure/structure_region without the control-transfer pre-scans
    (the decoder itself rejects unrepresentable control flow)."""
    import bisect

    # one past the last BODY insn (set below, before the outer region
    # call): an arm ending in `b fn_end` is an early exit — modeled as a
    # goto to a label placed at the tail split (Addendum 41)
    fn_end = [None]
    full_by_addr = {x.address: x for x in insns}

    def region(body, va_lo, va_hi, env, nc, alias, crosses=None,
                rid=0):
        # crosses accumulates (branch_target, if_node) for every if built in
        # this function; a nested branch whose target is an ENCLOSING if's
        # else-entry means the original source had a duplicate else arm
        # (gcc cross-jumping merged the copies) — the parent attaches its
        # else segs to that child after the recursion returns.
        if crosses is None:
            crosses = []
        segs = []
        run_start = 0
        i = 0
        n = len(body)
        addrs = [x.address for x in body]

        def idx_of(a):
            return bisect.bisect_left(addrs, a)

        while i < n:
            ins = body[i]
            # Addendum 42: place a pending goto label when the walk
            # reaches its address.  Addendum 57: this must fire in NESTED
            # region walks too — a goto target that lies inside a later
            # arm (e.g. bltz $v0 -> addr inside the next if's body) is
            # only visited by the CHILD walk; the old outermost-only
            # guard left those labels unplaced (unplaced-label=2064, the
            # biggest generation reject pool).  endlbl_placed keeps the
            # one-placement rule.
            # Addendum SWITCH-DUP: a label at this region's JOIN address
            # (va_hi of an arm) must be placed by the OUTER walk after
            # the if-merge — placing it inside the arm makes gcc emit it
            # one block early.  The outermost region (va_hi == fn_end)
            # keeps the old behavior.
            if ins.address in CTX.endlbl \
                    and ins.address not in CTX.endlbl_placed \
                    and not (ins.address == va_hi and va_hi != fn_end[0]) \
                    and CTX.cas_owner.get(ins.address, rid) == rid:
                CTX.endlbl_placed.add(ins.address)
                if i > run_start:
                    pre, env = G.decode_run(body[run_start:i], env, nc)
                    segs.append(("acts", pre))
                segs.append(("endlbl", CTX.endlbl[ins.address]))
                run_start = i
            if dead[0]:
                # Addendum DEAD-RAW: past an interior return the insns are
                # unreachable C — gcc deletes unreachable blocks wholesale
                # (gated-asm attempts included).  Collect the words and
                # hoist them into a #DWRET marker before the `return;`
                # (postprocess_s splices them into the .s after that
                # return's delay slot).
                deadw.append(struct.unpack(
                    "<I", G.img[ins.address - 0x1F0000:
                                ins.address - 0x1F0000 + 4])[0])
                if len(deadw) == 1:
                    deadw_a0.append(ins.address)
                run_start = i + 1
                i += 1
                continue
            if ins.mnemonic == "jr" and "$ra" in ins.op_str:
                # Addendum 78/92: INTERIOR RETURN — a jr ra before the
                # function's final one is a C 'return;' (the no-return
                # model).  gcc -O1 regenerates its own restore/jr here
                # and cross-jumps shared epilogues on its own.
                # Addendum 92: a REAL delay insn executes before the
                # return completes — decode it first (spill hooks
                # handle sp-relative sq/lq/lw/sw; branches/sp-writes/
                # ra-writes still reject with DSDBG2 evidence).
                if i + 1 >= n:
                    di = full_by_addr.get(ins.address + 4)
                    if di is not None and di.mnemonic != "nop":
                        raise G.Stop(f"delay-slot@{ins.address:08X}")
                else:
                    di = body[i + 1]
                dact = []
                if di is not None and di.mnemonic != "nop":
                    dt0 = G.toks_of(di)
                    ddst = G.rname(dt0[0][1]) if dt0 and dt0[0][0] == "r" \
                        else None
                    bad = (di.mnemonic in G.BRANCH_OPS
                           or di.mnemonic in ("beq", "bne", "j", "b",
                                              "jr", "jal", "jalr")
                           or ddst in (29, 31))
                    if bad:
                        if os.environ.get("DSDBG2"):
                            print("DSDBG2 %08X iret-delay %s %s" % (
                                va, di.mnemonic, di.op_str), flush=True)
                        raise G.Stop(
                            f"delay-slot@{ins.address:08X}")
                    dact, env = G.decode_run([di], env, nc)
                if i > run_start:
                    # Addendum DEAD-RAW-EP: if the run ends on a positive
                    # addiu $sp,$sp,imm it is this return's deallocate —
                    # decode it in gcc-owned epilogue mode (no raw .word,
                    # no #SHEPI marker; gcc's own restore is the match).
                    pe = body[i - 1] if i - 1 >= 0 else None
                    if pe is not None and pe.mnemonic == "addiu":
                        pp = [x.strip() for x in pe.op_str.split(",")]
                        if (len(pp) == 3 and pp[0] == "$sp"
                                and pp[1] == "$sp"):
                            try:
                                if int(pp[2], 0) > 0:
                                    CTX.iret_ep = True
                            except ValueError:
                                pass
                    acts, env = G.decode_run(body[run_start:i], env, nc)
                    CTX.iret_ep = False
                    segs.append(("acts", acts))
                segs.append(("acts", dact + [("mstmt", "return;")]))
                # Addendum DEAD-RAW: everything after this return is dead C
                # (gcc removes unreachable blocks wholesale) — raw-emit it.
                dead[0] = True
                # the code after a return is another path — reset the
                # value env so stale pre-return definitions don't leak
                env = {}
                run_start = i + 2
                i += 2
                continue
            if ins.mnemonic == "jr" and "$ra" not in ins.op_str:
                # Addendum SWITCH-DISPATCH: a table-loaded target + jr $rN
                # (switch statements).  `goto *atom;` compiles to `j $rN`
                # directly from the atom's register home (proven: gcc
                # 2.96 emits zero overhead for a register-asm var).  The
                # post-jr blocks are unreachable C — kept alive by the
                # label-address pinning pass in structure_local.
                rj = G.rname(G.toks_of(ins)[0][1])
                e = env.get(rj)
                if e is None or e[0] != "val":
                    raise G.Stop(f"jr-non-ra:{rj}")
                # anchor a label at the first post-jr insn: the jump
                # table is EXTERNAL data, so no branch inside the
                # function targets the case blocks — without an
                # address-taken label gcc deletes the whole region.
                lab = ins.address + 8
                if lab not in CTX.endlbl:
                    CTX.xjn += 1
                    CTX.endlbl[lab] = "SP_sw%d" % CTX.xjn
                # and every case-block start: read the table (the
                # lui+addiu base feeding the jr) straight from the image;
                # entries run until the first address outside the fn.
                _base = None
                for b in range(i - 2, max(0, i - 10), -1):
                    pb = G.toks_of(body[b])
                    if body[b].mnemonic == "addiu" and len(pb) >= 3 \
                            and pb[0][0] == "r" and pb[1][0] == "r" \
                            and G.rname(pb[0][1]) == G.rname(pb[1][1]):
                        lo = pb[2][1]
                        lo = lo if isinstance(lo, int) else int(lo, 0)
                        if lo >= 0x8000:
                            lo -= 0x10000
                        if b >= 1:
                            p2 = G.toks_of(body[b - 1])
                            if body[b - 1].mnemonic == "lui" \
                                    and len(p2) >= 2 and p2[0][0] == "r" \
                                    and G.rname(p2[0][1]) \
                                    == G.rname(pb[0][1]):
                                hi = p2[1][1]
                                hi = (hi if isinstance(hi, int)
                                      else int(hi, 0))
                                _base = ((hi << 16) + lo) & 0xFFFFFFFF
                                break
                if _base is not None:
                    ti = _base - 0x1F0000
                    if 0 <= ti <= len(G.img) - 4:
                        for e4 in range(64):
                            w = struct.unpack(
                                "<I", G.img[ti + 4 * e4:ti + 4 * e4 + 4])[0]
                            if not (va < w < va + size):
                                break
                            if w not in CTX.endlbl:
                                CTX.xjn += 1
                                CTX.endlbl[w] = "SP_sw%d" % CTX.xjn
                if i > run_start:
                    acts, env = G.decode_run(body[run_start:i], env, nc)
                    segs.append(("acts", acts))
                segs.append(("acts", [("mstmt", "goto *(%s);" % e[2])]))
                run_start = i + 2
                i += 2
                continue
            if ins.mnemonic in G.BRANCH_OPS or ins.mnemonic in ("beq", "bne"):
                # Addendum 90: a non-nop delay slot executes on BOTH
                # paths — decode it BEFORE the branch's if-node
                # (equivalent unless it writes a register the condition
                # reads).
                dact = []
                if i + 1 >= n:
                    di = full_by_addr.get(ins.address + 4)
                    if di is not None and di.mnemonic != "nop":
                        raise G.Stop(f"delay-slot@{ins.address:08X}")
                else:
                    di = body[i + 1]
                if di is not None and di.mnemonic != "nop":
                    if di.mnemonic in G.BRANCH_OPS or di.mnemonic in (
                            "beq", "bne", "j", "b", "jr", "jal", "jalr"):
                        raise G.Stop(f"delay-slot@{ins.address:08X}")
                    if ddst in (29, 31):
                        # Addendum 92c: the blanket sp rejection is
                        # dropped — the spill hooks decode all
                        # sp-relative delay traffic; only WRITES to
                        # $sp/$ra still reject (frame manipulation).
                        raise G.Stop(f"delay-slot@{ins.address:08X}")
                    bt0 = G.toks_of(ins)
                    dt0 = G.toks_of(di)
                    ddst = G.rname(dt0[0][1]) if dt0 and dt0[0][0] == "r" \
                        else None
                    cond_regs = [G.rname(x[1]) for x in bt0
                                 if x[0] == "r"]
                    if ddst is not None and ddst in cond_regs:
                        raise G.Stop(
                            f"delay-writes-tested@{ins.address:08X}")
                    dact, env = G.decode_run([di], env, nc)
                tgt = G.branch_target(ins)
                # Addendum EMPTY-THEN-CLAMP: the epilogue-zone clamp is
                # only meaningful when THIS region's end IS the function
                # end — a nested region's va_hi is a join, and clamping a
                # real epilogue-goto to it fabricates an empty-then
                # (branch re-targeted to the join, fallthrough empty).
                if tgt is not None and va_hi < tgt <= va_hi + 0x40 \
                        and tgt not in CTX.endlbl \
                        and fn_end[0] is not None and va_hi == fn_end[0]:
                    # Addendum 66: branch into the (frame-stripped)
                    # EPILOGUE — a guard branch jumping straight to the
                    # exit sequence (ld/lq run + addiu +K; jr), whose
                    # insns the strippers removed, used to fall out of
                    # every window (branch-target-miss / -out).  The
                    # epilogue is at most ~11 insns (8 sq restores +
                    # addiu + jr + nop); normalize the target to the
                    # region end so the proven join-at-end paths
                    # (label placed at va_hi, if-with-empty-else) take
                    # over.
                    tgt = va_hi
                # Addendum BRANCH-CASCADE: [test1 → T1][test2 → T2][b join]
                # — the original's short-circuit cascade with DISTINCT
                # landing points.  Rendering test1 as a nested if-node
                # swallows test2 inside its then-arm and gcc emits
                # bne-far polarity; the original's layout is the DIRECT
                # form: `if (c1) goto T1;` + positional continuation
                # (test2 becomes another direct goto, the bare-b becomes
                # a plain goto).
                _casc = False
                if (tgt is not None and tgt > ins.address
                        and va_lo <= tgt <= va_hi):
                    # conservative: only the TWO-TEST cascade
                    # [test1 → T1][test2 → T2][b join] — a bare-b-only
                    # trigger hijacked correctly-rendering shapes
                    # (00214D30/00215150 regressed with the unified rule).
                    _nxt = None
                    for _q in range(i + 2, min(i + 8, n)):
                        _x = body[_q]
                        if _x.mnemonic in ("beq", "bne", "beqz", "bnez",
                                           "bltz", "bgez", "blez",
                                           "bgtz"):
                            _t2 = G.branch_target(_x)
                            if _t2 is not None and _t2 != tgt \
                                    and _x.address < _t2 <= va_hi:
                                _nxt = _q
                            break
                    if _nxt is not None:
                        for _q in range(_nxt + 2, min(_nxt + 8, n)):
                            _x = body[_q]
                            if _x.mnemonic in ("b", "j"):
                                _casc = True
                            break
                    else:
                        # cascade TAIL: [test -> T][b -> T2] with T < T2
                        # (the test lands INSIDE, the b skips past) — the
                        # last test before the skip renders direct too.
                        # Unconstrained this hijacked 00214D30/00215150.
                        for _q in range(i + 2, min(i + 4, n)):
                            _x = body[_q]
                            if _x.mnemonic in ("beq", "bne", "beqz",
                                               "bnez", "bltz", "bgez",
                                               "blez", "bgtz"):
                                break
                            if _x.mnemonic in ("b", "j"):
                                _t3 = G.branch_target(_x)
                                if _t3 is not None and tgt < _t3:
                                    _casc = True
                                break
                if _casc:
                    if i > run_start:
                        acts, env = G.decode_run(body[run_start:i], env, nc)
                        segs.append(("acts", acts))
                    lbl = CTX.endlbl.get(tgt)
                    if lbl is None:
                        CTX.xjn += 1
                        lbl = "SP_cas%d" % CTX.xjn
                        CTX.endlbl[tgt] = lbl
                    CTX.cas_tgts.add(tgt)
                    CTX.cas_owner[tgt] = rid
                    producer = body[i - 1] if i > 0 else None
                    cond = G.extract_cond(producer, ins, env, None)
                    # A89b polarity: extract_cond returns the FALLTHROUGH
                    # condition — the direct-goto render needs the TAKEN
                    # condition, so override the kind from the mnemonic
                    # (same rule as the branch-to-exit path above).
                    if cond[0] == "mtest":
                        dmap = {"beqz": "bool0", "bnez": "bool1",
                                "bgez": "ge0", "bltz": "lt0",
                                "blez": "le0", "bgtz": "gt0"}
                        cond = ("mtest", cond[1],
                                dmap.get(ins.mnemonic, cond[2]))
                    # A57: the memory clobber blocks gcc's then-exit edge
                    # merge — without it gcc inverts `if (c) goto L;`
                    # into a bnez guard over the label.
                    segs.append(["if", cond,
                                 [("acts", [('mstmt',
                                     '__asm__ volatile("" : : : '
                                     '"memory");')]),
                                  ("xgoto", lbl)], None])
                    # BRANCH-CASCADE probe result: when the cascade test's
                    # fallthrough is itself a bare goto, gcc MERGES the
                    # goto pair and inverts the test (if(c)goto L + goto M
                    # -> bne !c,M).  A bare memory-clobber on the
                    # fallthrough edge (emits zero insns) blocks the merge
                    # and gcc keeps [beq -> L][b -> M] exactly like the
                    # original (proven by probe2.c on ee-gcc 2.96).
                    _q2 = i + 2
                    while _q2 < min(i + 4, n) and body[_q2].mnemonic == "nop":
                        _q2 += 1
                    if _q2 < n and body[_q2].mnemonic in ("b", "j"):
                        segs.append(("acts", [('mstmt',
                            '__asm__ volatile("" : : : "memory");')]))
                    run_start = i + 2
                    i += 2
                    continue
                if tgt is None or not (va_lo <= tgt <= va_hi) \
                        or tgt in loop_exits:
                    # GOTO (Addendum 41/42/44): a branch jumping past this
                    # region, to a registered function label, or to a LOOP
                    # EXIT — guard-goto with the polarity flipped to C.
                    # Addendum 70: a branch back to a LOOP TOP that lies
                    # BEFORE this (nested) region's window also lands
                    # here — the loop spans the region boundary.  Model
                    # it with the A44 DIRECT polarity (goto when the
                    # branch is taken), not the flipped guard form.
                    direct_top = tgt is not None and tgt in loop_tops
                    # Addendum 89b: BRANCH TO THE EXIT JR — the jr
                    # lives beyond the body end (structure_local
                    # excludes it), so fn_end < tgt <= fn_end+0x10.  A
                    # conditional branch there is `if (taken) return;`
                    # in the DIRECT polarity.
                    if (tgt is not None and fn_end[0] is not None
                            and fn_end[0] < tgt <= fn_end[0] + 0x10):
                        if i > run_start:
                            acts, env = G.decode_run(
                                body[run_start:i], env, nc)
                            segs.append(("acts", acts))
                        producer = body[i - 1] if i > 0 else None
                        cond = G.extract_cond(producer, ins, env, None)
                        if cond[0] == "mtest":
                            dmap = {"beqz": "bool0", "bnez": "bool1",
                                    "bgez": "ge0", "bltz": "lt0",
                                    "blez": "le0", "bgtz": "gt0"}
                            cond = ("mtest", cond[1],
                                    dmap.get(ins.mnemonic, cond[2]))
                        else:
                            _, E1, E2, k2, cr = cond
                            cond = ("mtest2", E1, E2, k2, cr)
                        segs.append(("if", cond,
                                     [("acts",
                                       [("mstmt", "return;")])], None))
                        run_start = i + 2
                        i += 2
                        continue
                    if (tgt is not None and ((tgt > va_hi
                            and fn_end[0] is not None and tgt <= fn_end[0])
                            or tgt in loop_exits or direct_top)):
                        lbl = CTX.endlbl.get(tgt)
                        if lbl is None:
                            CTX.xjn += 1
                            lbl = "SP_fe%d" % CTX.xjn
                            CTX.endlbl[tgt] = lbl
                        # Addendum 75/82: i == run_start (branch at the
                        # top of a region slice) is fine when the
                        # producer's value is already in env; at i == 0
                        # there is NO producer — extract_cond falls back
                        # to the branch's own rs (A82 cold path).
                        producer = body[i - 1] if i > 0 else None
                        acts = []
                        if i > run_start:
                            acts, env = G.decode_run(
                                body[run_start:i], env, nc)
                        cond = G.extract_cond(producer, ins, env, acts)
                        if cond[0] == "mtest":
                            if direct_top:
                                dmap = {"beqz": "bool0", "bnez": "bool1",
                                        "bgez": "ge0", "bltz": "lt0",
                                        "blez": "le0", "bgtz": "gt0"}
                                cond = ("mtest", cond[1],
                                        dmap.get(ins.mnemonic, cond[2]))
                            else:
                                flip = {"bool1": "bool0", "bool0": "bool1",
                                        "lt0": "ge0", "ge0": "lt0",
                                        "gt0": "le0", "le0": "gt0"}
                                cond = ("mtest", cond[1], flip[cond[2]])
                        else:
                            _, E1, E2, k2, cr = cond
                            cond = ("mtest2", E1, E2,
                                    k2 if direct_top
                                    else ("ne" if k2 == "eq" else "eq"),
                                    cr)
                        segs.append(("acts", dact + acts))
                        segs.append(("if", cond, [("xgoto", lbl)], None))
                        run_start = i + 2
                        i += 2
                        continue
                    if os.environ.get("BDBG"):
                        print(f"BDBG2 {va:08X} out tgt={tgt:08X} "
                              f"va_hi={va_hi:08X} "
                              f"fn_end={fn_end[0]:08X} "
                              f"ins={ins.mnemonic} @"
                              f"{ins.address:08X}", flush=True)
                    raise G.Stop(f"branch-target-out@{ins.address:08X}")
                if tgt <= ins.address:
                    # LOOP BACK-EDGE (Addendum 44): `b top` = goto;
                    # a conditional back-edge = `if (cond) goto top`
                    # (DIRECT polarity — the branch jumps when true).
                    if tgt in loop_tops:
                        lbl = CTX.endlbl[tgt]
                        if i > run_start:
                            run = body[run_start:i]
                            acts, env = G.decode_run(run, env, nc)
                            segs.append(("acts", dact + acts))
                        if ins.mnemonic == "b":
                            segs.append(("xgoto", lbl))
                        else:
                            producer = body[i - 1]
                            cond = G.extract_cond(producer, ins, env, None)
                            if cond[0] == "mtest":
                                dmap = {"beqz": "bool0", "bnez": "bool1",
                                        "bgez": "ge0", "bltz": "lt0",
                                        "blez": "le0", "bgtz": "gt0"}
                                cond = ("mtest", cond[1],
                                        dmap.get(ins.mnemonic, cond[2]))
                            else:
                                _, E1, E2, k2, cr = cond
                                cond = ("mtest2", E1, E2, k2, cr)
                            segs.append(("if", cond, [("xgoto", lbl)], None))
                        run_start = i + 2
                        i += 2
                        continue
                    raise G.Stop("backward-branch")
                tidx = idx_of(tgt)
                if tidx >= n and tgt != va_hi:
                    # Addendum 69 (extends 66): the exit zone is TWO-SIDED.
                    # (a) targets past va_hi = the stripped epilogue (A66);
                    # (b) targets BELOW va_hi that still miss = the JR /
                    # its delay slot — structure_local slices the jr OUT of
                    # body, so a `bnez` jumping straight to the return
                    # sequence bisects past the end (BDBG: tgt=002225A8 =
                    # jr addr, va_hi=jr+8).  Any miss within +-0x40 of the
                    # region end is a branch to the exit sequence:
                    # normalize to va_hi and let the join-at-end paths
                    # render it.
                    if abs(tgt - va_hi) <= 0x40:
                        tgt = va_hi
                        tidx = n
                    else:
                        if os.environ.get("BDBG"):
                            print(f"BDBG {va:08X} miss tgt={tgt:08X} "
                                  f"va_hi={va_hi:08X} "
                                  f"last={addrs[-1]:08X} n={n} "
                                  f"ins={ins.mnemonic} @"
                                  f"{ins.address:08X}", flush=True)
                        raise G.Stop(
                            f"branch-target-miss@{ins.address:08X}")
                if tidx <= i + 1:
                    tidx = i + 2
                # Addendum BRANCH-CASCADE clamp: a then-arm window may not
                # swallow a foreign-owned pending cascade label's block —
                # clamp at the earliest such label inside the span (the
                # label places in the cascade's owner region).
                _cas_clamp = None
                for _ca in CTX.cas_tgts:
                    _ci = idx_of(_ca)
                    if i + 2 < _ci < tidx:
                        if _cas_clamp is None or _ci < _cas_clamp:
                            _cas_clamp = _ci
                if _cas_clamp is not None:
                    tidx = _cas_clamp
                    tgt = body[tidx].address
                then = body[i + 2:tidx]
                else_segs = None
                else_env = None
                join_idx = tidx
                inverted = False
                early_goto = None
                early_goto_membar = False
                then_hi = tgt
                if (ins.mnemonic == "beq" and len(then) >= 2
                        and then[-2].mnemonic == "b"
                        and then[-1].mnemonic == "nop"):
                    # INVERTED if (gcc if-else-if cascade): beq jumps TO the
                    # body when true; the fallthrough is the else/next check
                    # ending in a jump to the join.  then = [tgt..join),
                    # clipped to this region's body (a parent's tail block
                    # beyond it belongs to the parent's own then).
                    try:
                        j = int(then[-2].op_str, 0)
                    except ValueError:
                        j = None
                    if j is not None and tidx < j <= va_hi:
                        jidx = idx_of(j)
                        if jidx > n:
                            jidx = n
                        if jidx <= tidx:
                            raise G.Stop("else-join-miss")
                        # BRANCH-CASCADE clamp (taken-block window): stop
                        # at the earliest foreign-owned pending cascade
                        # label inside the span.
                        _cas_clamp = None
                        for _ca in CTX.cas_tgts:
                            if CTX.cas_owner.get(_ca) == rid:
                                continue
                            _ci = idx_of(_ca)
                            if tidx < _ci < jidx:
                                if _cas_clamp is None or _ci < _cas_clamp:
                                    _cas_clamp = _ci
                        if _cas_clamp is not None:
                            jidx = _cas_clamp
                            # retarget the arm region's join at the
                            # cascade label — the arm exit goto then
                            # targets SP_casN and the emitter's
                            # fallthrough drop removes it (block600
                            # falls into block630 like the original).
                            j = body[jidx].address
                        else_insns = then[:-2]
                        then = body[tidx:jidx]
                        join_idx = jidx
                        inverted = True
                        then_hi = j
                        if else_insns:
                            try:
                                else_segs, else_env = region(
                                    else_insns, else_insns[0].address, j,
                                    dict(env), nc, alias, crosses)
                            except G.Stop as e:
                                raise G.Stop(f"{e} <else-of-{ins.address:08X}>")
                            if not else_segs:
                                # Addendum EMPTY-ELSE: an else arm whose
                                # instructions all folded into env (e.g.
                                # move $sN,$zero constant-folds) has empty
                                # acts but defines live values — not empty.
                                raise G.Stop("empty-else")
                if (not inverted and len(then) >= 2
                        and then[-2].mnemonic == "b"
                        and then[-1].mnemonic == "nop"):
                    try:
                        j = int(then[-2].op_str, 0)
                    except ValueError:
                        j = None
                    if j is not None and tidx < j <= va_hi:
                        jidx = idx_of(j)
                        if jidx > n:
                            jidx = n
                        if jidx <= tidx:
                            raise G.Stop("else-join-miss")
                        # BRANCH-CASCADE clamp (taken-block window):
                        _cas_clamp = None
                        for _ca in CTX.cas_tgts:
                            if CTX.cas_owner.get(_ca) == rid:
                                continue
                            _ci = idx_of(_ca)
                            if tidx < _ci < jidx:
                                if _cas_clamp is None or _ci < _cas_clamp:
                                    _cas_clamp = _ci
                        if _cas_clamp is not None:
                            jidx = _cas_clamp
                        else_insns = body[tidx:jidx]
                        try:
                            else_segs, else_env = region(
                                else_insns, tgt, j, dict(env), nc, alias,
                                crosses, rid=rid + 1)
                        except G.Stop as e:
                            raise G.Stop(f"{e} <else-of-{ins.address:08X}>")
                        if not else_segs:
                            raise G.Stop("empty-else")
                        then = then[:-2]
                        join_idx = jidx
                        # Addendum 57: the original's then-arm ends in an
                        # EXPLICIT `b join` — keep it as `goto lbl;` (the
                        # old swallow made the then-arm fall through, and
                        # gcc canonicalized tiny-then/huge-else if/elses
                        # into bnez-over-the-else with the call block
                        # relocated to the tail: 002A85A0 class, 211-227B).
                        # A plain goto gets tail-merged back to the flip;
                        # a memory-clobber barrier before it makes the
                        # exit edge unmergeable — gcc then places the
                        # then-arm inline (beq-if-false + jal), the
                        # original's exact layout (probed 002A85A0).
                        lbl = CTX.endlbl.get(j)
                        if lbl is None:
                            CTX.xjn += 1
                            lbl = "SP_fe%d" % CTX.xjn
                            CTX.endlbl[j] = lbl
                        early_goto = lbl
                        early_goto_membar = True
                    elif j is not None and j > va_hi and fn_end[0] is not None \
                            and j <= fn_end[0]:
                        # GOTO ARM (Addendum 41/42): the then-arm jumps
                        # past this region but inside the function —
                        # `if (c) { ...; goto lbl; }`.  Model as a goto to
                        # a label placed wherever the walk reaches j.
                        lbl = CTX.endlbl.get(j)
                        if lbl is None:
                            CTX.xjn += 1
                            lbl = "SP_fe%d" % CTX.xjn
                            CTX.endlbl[j] = lbl
                        then = then[:-2]
                        early_goto = lbl
                # Addendum 82b: same relaxation as A75 — an empty run
                # (branch at a slice boundary) and i == 0 (no producer;
                # extract_cond falls back to the branch's own rs) are
                # both renderable.
                producer = body[i - 1] if i > 0 else None
                run = body[run_start:i]
                acts2 = []
                if i > run_start:
                    acts2, env2 = G.decode_run(run, env, nc)
                    env = env2
                else:
                    env2 = env
                cond = G.extract_cond(producer, ins, env, acts2)
                if not inverted and cond[0] == "mtest2":
                    # Standard layout branches when FALSE (bne skips the
                    # body): the C polarity is the INVERSE of the mnemonic.
                    # Inverted ifs branch when TRUE and keep direct polarity.
                    _, E1, E2, k2, cr = cond
                    cond = ("mtest2", E1, E2,
                            "ne" if k2 == "eq" else "eq", cr)
                then_lo = then[0].address if then else ins.address
                try:
                    then_segs, then_env = region(then, then_lo, then_hi, dict(env),
                                                 nc, alias, crosses,
                                                 rid=rid + 1)
                except G.Stop as e:
                    raise G.Stop(f"{e} <then-of-{ins.address:08X}>")
                if early_goto is not None:
                    if early_goto_membar:
                        # Addendum 57: zero-output volatile asm with a
                        # memory clobber — blocks gcc's then-exit edge
                        # merge, pinning the original's if layout
                        then_segs = then_segs + [
                            ("acts", [("mstmt",
                                       '__asm__ volatile("" : : : "memory");')]),
                            ("xgoto", early_goto)]
                    else:
                        then_segs = then_segs + [("xgoto", early_goto)]
                if else_segs is None:
                    for r, e2 in then_env.items():
                        if e2[0] != "val":
                            continue
                        if r in env and env[r][0] == "val":
                            alias[e2[2]] = env[r][2]
                        elif r not in env:
                            env[r] = e2
                else:
                    for r, e2 in then_env.items():
                        if e2[0] != "val" or r in env:
                            continue
                        if r in else_env and else_env[r] == e2:
                            env[r] = e2
                    # Addendum 86b: same carry for ELSE-arm atoms — the
                    # else path's own value survives the join physically
                    # (the walk continues through the else arm; env here
                    # IS the else-path env, so only then-arm values need
                    # the carry above — but a value the ELSE arm defined
                    # and the THEN arm didn't touch is also live).
                    for r, e2 in else_env.items():
                        if e2[0] != "val" or r in env:
                            continue
                        if isinstance(e2[2], str) and (
                                e2[2] == f"SP_r{r}"
                                or e2[2] == ARG_REGS.get(r)):
                            env[r] = e2
                    # Addendum 86: ENV-MERGE v1 — a then-arm value whose
                    # register atom has a FUNCTION-SCOPE declaration
                    # survives the join physically (the register holds
                    # the taken path's value; the other arm did not
                    # reassign it — the alias machinery owns conflicts).
                    # Carry it so post-join code can use the value
                    # (the alu-cold 15x2 class).
                    for r, e2 in then_env.items():
                        if e2[0] != "val" or r in env:
                            continue
                        if isinstance(e2[2], str) and (
                                e2[2] == f"SP_r{r}"
                                or e2[2] == ARG_REGS.get(r)):
                            env[r] = e2
                if not then_segs or all(s == ("acts", []) for s in then_segs):
                    raise G.Stop("empty-then")
                ifnode = ["if", cond, then_segs, else_segs]
                if inverted:
                    # 5th/6th slots: inverted marker + join address (the
                    # emitter shares one end-label per join address).
                    ifnode.append("inv")
                    ifnode.append(j)
                if else_segs is not None and not inverted:
                    # cross-jump: an earlier if whose branch targets THIS
                    # if's else-entry shares this else arm.  Emitting the
                    # arm twice does NOT re-merge (ee-gcc 2.96 won't), so
                    # the children get `goto lbl;` and this else carries
                    # the label — one shared block, like the original.
                    kids = [cnode for ctgt, cnode in crosses
                            if ctgt == tgt and cnode[0] == "if"
                            and cnode[3] is None]
                    if kids:
                        CTX.xj += 1
                        lbl = "SP_xj%d" % CTX.xj
                        for cnode in kids:
                            cnode[3] = [("xgoto", lbl)]
                        ifnode.append(lbl)
                segs.append(("acts", dact + acts2))
                if not inverted:
                    crosses.append((tgt, ifnode))
                segs.append(ifnode)
                # Addendum 80: NO JOIN MAY SKIP a registered-unplaced
                # label — clamp the walk to the earliest such label
                # (JTDBG: joins swallow guard-goto targets; the arm
                # walks visit only their own rendered windows).  The
                # clamp re-walks the unrendered window so the label's
                # insn gets decoded and the label placed.
                pends = [idx_of(J) for J in CTX.endlbl
                         if J not in CTX.endlbl_placed
                         and i < idx_of(J) < join_idx]
                if pends:
                    join_idx = min(pends)
                run_start = join_idx
                i = join_idx
                continue
            if ins.mnemonic in ("j", "b"):
                # BARE GOTO (Addendum 42): an unconditional jump mid-stream
                # — `goto lbl;` with code continuing after it.  Record the
                # label at the target (same machinery as conditional
                # gotos); fallthrough decoding continues at i+2.
                t2 = G.branch_target(ins)
                # Addendum 66/69: a bare `b`/`j` (capstone renders
                # `beq $zero,$zero` as `b`) jumping into the frame-stripped
                # epilogue zone (the exit `jr $ra` sits just past the last
                # body insn) is normalized to the region end, mirroring the
                # conditional-branch A66 handling, so it becomes a goto to
                # the exit label.
                if t2 is not None and fn_end[0] is not None \
                        and fn_end[0] < t2 <= fn_end[0] + 0x40 \
                        and t2 not in CTX.endlbl:
                    t2 = fn_end[0]
                # Addendum 71: BACKWARD bare goto = the loop back-edge
                # itself (`b top` ends every A44 loop).  `b` is not in
                # BRANCH_OPS, so the conditional path never sees it and
                # these died here (69-strong uncond-jump class).  Emit
                # the A44 back-edge goto; the loop's exit-label machinery
                # handles what follows.
                if t2 is not None and t2 <= ins.address \
                        and t2 in loop_tops:
                    lbl = CTX.endlbl.get(t2)
                    if lbl is None:
                        CTX.xjn += 1
                        lbl = "SP_fe%d" % CTX.xjn
                        CTX.endlbl[t2] = lbl
                    if i > run_start:
                        pre, env = G.decode_run(body[run_start:i], env, nc)
                        segs.append(("acts", pre))
                    segs.append(("xgoto", lbl))
                    run_start = i + 2
                    i += 2
                    continue
                if i + 1 < n and body[i + 1].mnemonic == "nop" and \
                        t2 is not None and t2 > ins.address and \
                        fn_end[0] is not None and t2 <= fn_end[0]:
                    lbl = CTX.endlbl.get(t2)
                    if lbl is None:
                        CTX.xjn += 1
                        lbl = "SP_fe%d" % CTX.xjn
                        CTX.endlbl[t2] = lbl
                    if i > run_start:
                        pre, env = G.decode_run(body[run_start:i], env, nc)
                        segs.append(("acts", pre))
                    segs.append(("xgoto", lbl))
                    run_start = i + 2
                    i += 2
                    continue
                raise G.Stop(f"uncond-jump@{ins.address:08X}")
            i += 1
        tail = body[run_start:i]
        # Addendum 41: the outermost region splits its tail at any pending
        # early-exit labels (b fn_end targets), decoding each slice in
        # order so values stay live across the label.
        tail = body[run_start:i]
        # Addendum 69: labels registered AT this region's own va_hi (the
        # normalized exit targets from the A66/A69 miss windows) must be
        # placed at the region end in EVERY region, not just the top
        # level — nested regions own their join ends.
        if CTX.endlbl:
            for J in sorted(J for J in CTX.endlbl
                            if J == va_hi and J not in CTX.endlbl_placed
                            and CTX.cas_owner.get(J, rid) == rid):
                pre, env = G.decode_run(body[run_start:n], env, nc)
                segs.append(("acts", pre))
                segs.append(("endlbl", CTX.endlbl[J]))
                CTX.endlbl_placed.add(J)
                run_start = n
        # Addendum SWITCH-DUP: `tail` was sliced at line ~3215 with the
        # OLD run_start — after the va_hi-label decode advanced run_start
        # to n, the stale slice re-decoded already-rendered windows (the
        # switch tail: every call rendered 2x, gcc cross-jumped them).
        # Resync: tail starts at the advanced run_start.
        tail = body[run_start:i]
        if fn_end[0] is not None and va_hi == fn_end[0] and CTX.endlbl:
            lo = body[run_start].address if run_start < n else va_hi
            marks = sorted(J for J in CTX.endlbl
                           if lo <= J <= va_hi
                           and J not in CTX.endlbl_placed)
            pos = run_start
            for J in marks:
                jidx = idx_of(J)
                if jidx > n:
                    jidx = n
                if jidx < pos:
                    raise G.Stop("endlbl-order")
                pre, env = G.decode_run(body[pos:jidx], env, nc)
                segs.append(("acts", pre))
                segs.append(("endlbl", CTX.endlbl[J]))
                CTX.endlbl_placed.add(J)
                pos = jidx
            tail = body[pos:i]
        tacts, env = G.decode_run(tail, env, nc)
        segs.append(("acts", tacts))
        return segs, env

    jr_idx = None
    for kk, x in enumerate(insns):
        if x.mnemonic == "jr":
            if "$ra" not in x.op_str:
                # Addendum SWITCH-DISPATCH: non-ra jrs are table jumps —
                # the walk's handler renders them as `goto *atom;`; not
                # candidates for the function exit.
                continue
            # Addendum 78: the LAST jr is the function exit; earlier jrs
            # are interior returns (the no-return model renders them as
            # C 'return;').  Keep scanning instead of breaking.
            jr_idx = kk
    if jr_idx is None:
        if os.environ.get("NJDBG"):
            tail_txt = " ".join(x.mnemonic for x in insns[-6:])
            print(f"NJDBG {va:08X} no-jr tail: {tail_txt}", flush=True)
        raise G.Stop("no-jr")
    if any(x.mnemonic != "nop" for x in insns[jr_idx + 1:]):
        raise G.Stop("code-after-jr")
    alias = {}
    body = insns[:jr_idx]
    # top-level va_hi = one past the last body insn: a branch targeting the
    # (frame-stripped) epilogue is a branch to the region's own end.
    top_hi = (body[-1].address + 4) if body else va
    fn_end[0] = top_hi

    # Addendum 44: loop pre-scan — every backward branch defines a loop
    # (top = target).  Tops get labels; each loop's exit label sits just
    # past its back-edge (back+8).  The walk turns exit branches into
    # guard-gotos and the back-edge itself into a goto.
    loop_tops = set()
    loop_exits = set()
    for _i in body:
        if _i.mnemonic != "b" and _i.mnemonic not in G.BRANCH_OPS \
                and _i.mnemonic not in ("beq", "bne"):
            continue
        _t = G.branch_target(_i)
        if _t is not None and _t < _i.address:
            loop_tops.add(_t)
            if _i.address + 8 <= top_hi:
                loop_exits.add(_i.address + 8)
    for _a in sorted(loop_tops | loop_exits):
        if _a not in CTX.endlbl:
            CTX.xjn += 1
            CTX.endlbl[_a] = "SP_fe%d" % CTX.xjn

    # Addendum 60: goto-label ORDERING.  A guard-goto registered while
    # walking a LATER arm (the then-arm) can target an address inside an
    # ALREADY-WALKED arm (the else-arm is recursed FIRST) — the walk never
    # revisits that address, so its label is never placed and the source
    # fails the unplaced-label guard (1,533-row pool).  Dry-run the walk to
    # collect the complete registration table, then clear only the placed
    # set and re-walk for real.
    # Addendum SWITCH-DISPATCH pre-pass: register table-case labels
    # BEFORE the walk — early branches may target case blocks that sit in
    # the A66 epilogue-zone distance; without prior registration the
    # clamp misroutes them to the exit.
    for kk, x in enumerate(body):
        if x.mnemonic == "jr" and "$ra" not in x.op_str:
            _base = None
            for b in range(kk - 2, max(0, kk - 10), -1):
                pb = G.toks_of(body[b])
                if body[b].mnemonic == "addiu" and len(pb) >= 3                         and pb[0][0] == "r" and pb[1][0] == "r"                         and G.rname(pb[0][1]) == G.rname(pb[1][1]):
                    lo = pb[2][1]
                    lo = lo if isinstance(lo, int) else int(lo, 0)
                    if lo >= 0x8000:
                        lo -= 0x10000
                    if b >= 1:
                        p2 = G.toks_of(body[b - 1])
                        if body[b - 1].mnemonic == "lui"                                 and len(p2) >= 2 and p2[0][0] == "r"                                 and G.rname(p2[0][1])                                 == G.rname(pb[0][1]):
                            hi = p2[1][1]
                            hi = (hi if isinstance(hi, int)
                                  else int(hi, 0))
                            _base = ((hi << 16) + lo) & 0xFFFFFFFF
                            break
            if _base is not None:
                ti = _base - 0x1F0000
                if 0 <= ti <= len(G.img) - 4:
                    for e4 in range(64):
                        w = struct.unpack(
                            "<I", G.img[ti + 4 * e4:ti + 4 * e4 + 4])[0]
                        if not (va < w < va + size):
                            break
                        if w not in CTX.endlbl:
                            CTX.xjn += 1
                            CTX.endlbl[w] = "SP_sw%d" % CTX.xjn

    dead = [False]
    deadw = []
    deadw_a0 = []
    # Addendum AT-PIN: $at-home constant materialization — when the body
    # references $1, treat it as pinned so or/addu/daddu-into-$at and
    # consumers keep the original's registers instead of gcc's choice.
    if any("$at" in x.op_str or "$1" in x.op_str
           for x in insns):
        PIN.add(1)
    else:
        PIN.discard(1)
    try:
        region(body, va, top_hi, {}, [0], alias)
    except G.Stop:
        pass
    CTX.endlbl_placed.clear()
    CTX.cas_tgts.clear()
    CTX.cas_owner.clear()
    dead[0] = False
    del deadw[:]
    del deadw_a0[:]
    segs, _ = region(body, va, top_hi, {}, [0], alias)
    # Addendum SWITCH-DISPATCH: `goto *atom;` leaves the following case
    # blocks unreachable in C — gcc would delete them.  Pin every placed
    # label's address right after each goto-star (address-taken labels
    # keep their blocks; gcc 2.96 supports GNU label values).
    if CTX.endlbl:
        pins = ",".join("&&%s" % l for l in CTX.endlbl.values())

        pinned = [False]

        def _pin_gotostar(ss):
            if pinned[0]:
                return
            for seg in ss:
                if seg[0] == "acts":
                    for x in seg[1]:
                        if x[0] == "mstmt" and x[1].startswith("goto *("):
                            # function-scope static &&label table: how gcc
                            # itself implements switches — zero function
                            # code, constants in a custom section the
                            # verify pipelines strip.  "r"(&&lbl) register
                            # inputs are NOT usable: gcc materializes
                            # every address (12 insns of bloat).  Goes in
                            # the HEAD decls: gcc 2.96 (C89) rejects a
                            # mid-block static declaration.
                            decl = ('static void *SP_jt[] '
                                    '__attribute__((section('
                                    '".junktab"))) = {%s};' % pins)
                            if decl not in CTX.decls:
                                CTX.decls.append(decl)
                            pinned[0] = True
                            return
                elif seg[0] in ("xgoto", "endlbl", "mraw"):
                    continue
                else:
                    if seg[2] is not None:
                        _pin_gotostar(seg[2])
                    if seg[3] is not None:
                        _pin_gotostar(seg[3])

        _pin_gotostar(segs)
    if deadw:
        # The walk ends at the frame-stripped body — the original's exit
        # run (ld ra / addiu / jr / nop) was stripped off, but its words
        # are part of the dead tail to the true function end.  Pull the
        # remainder straight from the image so the dead region covers
        # [interior return + 8, va + size) contiguously.
        nxt = deadw_a0[0] + 4 * len(deadw)
        end = va + size
        while nxt < end:
            deadw.append(struct.unpack(
                "<I", G.img[nxt - 0x1F0000:nxt - 0x1F0000 + 4])[0])
            nxt += 4
        _attach_dwret(segs, deadw)
    return segs, alias


def build_macro_source(va, macros_text, segs, ctx):
    if getattr(ctx, "extepi", None):
        # BEFORE emit: the marker must mutate segs pre-walk (the exit-run
        # ext junk words — postprocess_s splices them after the exit
        # `ld $31`).
        _attach_extepi(segs, ctx.extepi, "#EXTEPI")
    if getattr(ctx, "extepi_a", None):
        # post-deallocate junk (original tail = [addiu +K][junk], window
        # truncated before gcc's jr): #EXTEPIA splices after the final
        # addiu and postprocess drops gcc's trailing j/nops.
        _attach_extepi(segs, ctx.extepi_a, "#EXTEPIA")
    ctx_params = ctx.params
    stmts = []
    decls = list(ctx.decls)
    ext = []
    eseen = set()

    def emit(segs_, indent):
        for seg in segs_:
            if seg[0] == "xgoto":
                stmts.append("    " * indent + "goto " + seg[1] + ";")
                continue
            if seg[0] == "endlbl":
                # BRANCH-CASCADE: a goto whose label is emitted IMMEDIATELY
                # after it is a fallthrough — drop it so chained blocks
                # (block600 falls into block630) match the original's
                # layout (gcc does not always remove these across scopes).
                if stmts and stmts[-1].rstrip().endswith(
                        "goto %s;" % seg[1]):
                    stmts.pop()
                stmts.append("    " * indent + seg[1] + ": ;")
                if seg[1].startswith("SP_cas") and _cas_guard[0]:
                    # CROSSJUMP-GUARD: a cascade block whose head is
                    # identical to another arm's head gets cross-jumped by
                    # gcc (one shared copy — the original keeps BOTH).  A
                    # volatile asm with a dummy register input emits zero
                    # insns but makes the RTL blocks differ, blocking the
                    # merge (proven by probe3.c on ee-gcc 2.96).
                    stmts.append("    " * indent +
                                 '__asm__ volatile("" : : '
                                 '"r"(%s));' % _cas_guard[0])
                continue
            if seg[0] == "acts":
                for a in seg[1]:
                    if a[0] == "mdecl":
                        decls.append("    " + a[1])
                    elif a[0] == "mstmt":
                        stmts.append("    " * indent + a[1])
                    else:
                        l = "extern u32 func_%08X();" % a[1]
                        if l not in eseen:
                            eseen.add(l)
                            ext.append(l)
            else:
                _, cond, then_segs, else_segs = seg[:4]
                lbl = seg[4] if len(seg) > 4 else None
                if cond[0] == "mtest2":
                    _, E1, E2, k2, cr = cond
                    if cr is not None:
                        # pin the comparand to the original's li register
                        E2s = (f"({{ register u32 _c asm(\"${cr}\") = "
                               f"(u32)({E2}); _c; }})")
                    else:
                        E2s = f"({E2})"
                    if k2 == "eq":
                        text = f"if (({E1}) == {E2s})"
                    else:
                        text = f"if (({E1}) != {E2s})"
                else:
                    _, E, kind = cond
                    if kind == "bool0":
                        text = f"if (!({E}))"
                    elif kind == "bool1":
                        text = f"if ({E})"
                    elif kind == "ge0":
                        text = f"if ((s32)({E}) >= 0)"
                    elif kind == "lt0":
                        text = f"if ((s32)({E}) < 0)"
                    elif kind == "le0":
                        text = f"if ((s32)({E}) <= 0)"
                    else:
                        text = f"if ((s32)({E}) > 0)"
                if len(seg) > 4 and seg[4] == "inv":
                    # INVERTED if (beq-to-body cascade): emit the branch
                    # explicitly — `if (c) goto Lthen;` + else inline +
                    # `goto Lend;` + Lthen: then-body + Lend:.  One end
                    # label per join ADDRESS (nested ifs sharing the join
                    # borrow the outermost label; emit is outer-first).
                    J = seg[5]
                    if J not in CTX.xjlbl:
                        CTX.xjn += 1
                        CTX.xjlbl[J] = "SP_ce%d" % CTX.xjn
                        own = True
                    else:
                        own = False
                    lend = CTX.xjlbl[J]
                    CTX.xjn += 1
                    lthen = "SP_ct%d" % CTX.xjn
                    stmts.append("    " * indent + text + f" goto {lthen};")
                    if else_segs is not None:
                        emit(else_segs, indent)
                    stmts.append("    " * indent + f"goto {lend};")
                    stmts.append("    " * indent + f"{lthen}: ;")
                    emit(then_segs, indent + 1)
                    if own:
                        stmts.append("    " * indent + f"{lend}: ;")
                    continue
                stmts.append("    " * indent + text + " {")
                emit(then_segs, indent + 1)
                if else_segs is not None:
                    stmts.append("    " * indent + "} else {")
                    if lbl:
                        stmts.append("    " * (indent + 1) + lbl + ": ;")
                    emit(else_segs, indent + 1)
                stmts.append("    " * indent + "}")

    # pick the crossjump-guard atom BEFORE emit (dd not built yet)
    _cas_guard = [None]
    for _cand in ("SP_a0", "SP_a1", "SP_a2", "SP_a3",
                  "SP_r2", "SP_r3", "SP_r4", "SP_r5"):
        if any(_cand + " " in d or _cand + ";" in d
               or _cand + " asm" in d for d in decls):
            _cas_guard[0] = _cand
            break
    emit(segs, 1)
    if not stmts:
        raise G.Stop("empty-body")
    seen = set()
    dd = [d for d in decls if not (d in seen or seen.add(d))]
    # Addendum EXT-SCRATCH: scratch-reg atom decls become FILE-SCOPE
    # global register vars — identical text, but gcc never saves/restores
    # a global register var, matching the original's clobber-without-save.
    gdecls = []
    ld2 = []
    for d in dd:
        m_g = re.match(r"    register u32 SP_r(\d+) asm\(\"\$(\d+)\"\);", d)
        if m_g and int(m_g.group(1)) in getattr(ctx, "ext_scratch",
                                               frozenset()):
            gdecls.append(d.strip())
        else:
            ld2.append(d)
    dd = ld2
    head = macros_text
    if ctx.gp:
        head += "\n".join(ctx.gp) + "\n"
    head += "\n".join(ext) + "\n"
    if gdecls:
        head += "\n".join(gdecls) + "\n"
    # ---- declarations first (C89: no decls after statements) ----
    decl_body = ""
    if ctx.frame:
        K, RO, junk = ctx.frame
        for i, t in enumerate(FRAME_RECIPES[(K, RO)]):
            decl_body += "    volatile %s v%d;\n" % (t, i)
    if getattr(ctx, "sqlocals", None):
        for i in range(ctx.sqlocals):
            decl_body += "    volatile u32 w%d;\n" % i
    if ctx_params:
        names = ", ".join(f"arg_a{r - 4}" for r in sorted(ctx_params))
        head += f"void func_{va:08X}({names})\n{{\n"
        for r in sorted(ctx_params):
            head += f"    u32 arg_a{r - 4};\n"
    else:
        head += f"void func_{va:08X}(void)\n{{\n"
    for d in dd:
        head += d + "\n"
    head += decl_body
    # ---- statements: SPRA marker first, then dead-junk .word blocks ----
    if getattr(ctx, "sq_ra", None) is not None:
        head += '    __asm__ volatile("#SPRA %#x");\n' % ctx.sq_ra
    if getattr(ctx, "shepi", False) \
            and os.environ.get("SHEPI_MODE") != "gcc":
        head += '    __asm__ volatile("#SHEPI");\n'
    if getattr(ctx, "sq_frame_map", None):
        head += '    __asm__ volatile("%s");\n' % ctx.sq_frame_map
    if getattr(ctx, "saveraw", False):
        head += '    __asm__ volatile("#SAVERAW");\n'
    if ctx.frame:
        txt = "\\n\\t".join(
            ".word 0x%X" % struct.unpack("<I", G.img[
                x.address - 0x1F0000:x.address - 0x1F0000 + 4])[0]
            for x in ctx.frame[2])
        head += '    __asm__ volatile("%s");\n' % txt
    if ctx.sqjunk:
        txt = "\\n\\t".join(
            ".word 0x%X" % struct.unpack("<I", G.img[
                x.address - 0x1F0000:x.address - 0x1F0000 + 4])[0]
            for x in ctx.sqjunk)
        head += '    __asm__ volatile("%s");\n' % txt
    return head + "\n".join(stmts) + "\n}\n"


def main():
    G.decode_run = macro_decode_run
    G.extract_cond = macro_extract_cond
    global CTX
    if os.environ.get("PINNIFY"):
        # Addendum 20 backend v0: hoist nested macro calls into pinned
        # register-file tie statements (validated by hand on 00223500)
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
        import pinnify as _pf
        def _pin(src):
            return _pf.pinnify_c(src)[0]
    else:
        _pin = None
    maxbytes = int(sys.argv[1]) if len(sys.argv) > 1 else 400
    maxfuncs = int(sys.argv[2]) if len(sys.argv) > 2 else 300
    # Shard knobs (optional): minbytes + an inclusive VA window so two
    # machines can sweep disjoint slices (distinct log names!).
    minbytes = int(sys.argv[3]) if len(sys.argv) > 3 else 0
    va_lo = int(sys.argv[4], 0) if len(sys.argv) > 4 else 0
    va_hi = int(sys.argv[5], 0) if len(sys.argv) > 5 else 0xFFFFFFFF
    matched = set(l.strip().split(":")[0].split("@")[0]
                  for l in open(f"{ROOT}/src_ro9/matched.txt") if l.strip())
    spec = []
    scanned = 0
    built = 0
    for s in sorted(glob.glob(f"{ROOT}/ro9/func_*.s")):
        stem = os.path.basename(s)[:-2]
        if stem in matched:
            continue
        va, size, insns = load_insns_full(stem)
        if size > maxbytes or size < minbytes \
                or not (va_lo <= va <= va_hi):
            continue
        # Addendum 59: the widen gate was scoping, not a decode requirement
        # — 1,021 unmatched functions have no dsll32/dsra32 and 843 of
        # them structure fine through the (now much stronger) macro
        # pipeline.  NOWIDEN=0 restores the old filter.
        if os.environ.get("NOWIDEN", "1") == "0" \
                and not any(i.mnemonic in G.WIDEN for i in insns):
            continue
        scanned += 1
        if len(insns) < size // 4:
            REJECT["mmi"] = REJECT.get("mmi", 0) + 1
            continue
        sq_frame = strip_sq_frame(insns)
        if sq_frame is None and os.environ.get("SPILL"):
            # Addendum 65: leaf/SD-frame lane (SPILL-gated like the body
            # spill hooks it depends on) — accepts addiu-pair frames with
            # any save/restore runs and no junk requirement.
            sq_frame = strip_leaf_frame(insns)
        sqjunk = None
        sq_ra = sq_nsaves = K_sq = None
        sq_map = None
        ext_scratch = frozenset()
        extepi = []
        extepi_a = []
        extepi_tail = False
        sq_comps = ("ee-gcc2.95.3-114", "ee-gcc2.95.2-273a",
                    "ee-gcc2.95.3-136")
        if sq_frame is not None:
            insns = sq_frame[0]
            comp_tag = sq_frame[2]
            sqjunk = sq_frame[3]
            sq_ra, sq_nsaves = sq_frame[4], sq_frame[5]
            K_sq = sq_frame[1]
            sq_pro, sq_epi = sq_frame[6], sq_frame[7]
            sq_map = sqorig_marker(sq_pro, sq_epi)
            # Addendum EXT-SCRATCH: scratch regs + the bogus epilogue-side
            # sq words (raw, re-read from the image — capstone's synthetic
            # sq carries no bytes) to splice back via #EXTEPI.
            ext_scratch = sq_frame[8] if len(sq_frame) > 8 else frozenset()
            # Addendum EXT-ORDER: the original's exit junk may sit BEFORE
            # the frame deallocate (212A10) or AFTER it (00346e50, where
            # the window also truncates before gcc's jr).  Split by the
            # addiu position in the epilogue run.
            _add = [k for k, x in enumerate(sq_epi)
                    if x.mnemonic == "addiu" and "$sp" in x.op_str]
            _ak = _add[-1] if _add else len(sq_epi)
            extepi = [struct.unpack(
                "<I", G.img[x.address - 0x1F0000:x.address - 0x1F0000 + 4])[0]
                for x in sq_epi[:_ak] if x.mnemonic == "sq"
                and "$sp" in x.op_str]
            extepi_a = [struct.unpack(
                "<I", G.img[x.address - 0x1F0000:x.address - 0x1F0000 + 4])[0]
                for x in sq_epi[_ak + 1:] if x.mnemonic == "sq"
                and "$sp" in x.op_str]
            saveraw = bool(_pro_saveish := [
                x for x in sq_pro[1:]
                if x.mnemonic in ("sd", "sq") and "$sp" in x.op_str]
            ) and all(any(x is y for y in sqjunk)
                      for x in _pro_saveish)
            extepi_tail = (len(sq_epi) > 0 and _add
                           and _ak == len(sq_epi) - 1)
            stripped = insns
            frame_info = None
        elif not any("$sp" in x.op_str for x in insns):
            # Addendum 61: FRAMELESS functions — census v2 (tools/roundtrip/
            # frame_census_v2.py) found 466 of the 1,336 frame rejects have
            # ZERO $sp traffic: no prologue, no saves, nothing to strip.
            # Every frame stripper correctly fails on them; the body is the
            # whole function.  frame_info=None is already the standard-lane
            # default, so downstream code needs no changes.
            comp_tag = "ee-gcc2.96"
            stripped = insns
            frame_info = None
        else:
            comp_tag = "ee-gcc2.96"
            stripped = G.strip_call_frame(insns)
            frame_info = None
            if stripped is None:
                fa = strip_frame_align(insns)
                if fa is not None:
                    stripped, frame_info = fa[0], (fa[1], fa[2], fa[3])
        if stripped is None:
            REJECT["frame"] = REJECT.get("frame", 0) + 1
            continue
        # no-call gate REMOVED (Addendum 35): the jal requirement was early
        # scoping — frameless widen functions without calls build the same
        # way (leaf bodies; jalr-only callers handled by the fpcall path)
        built_this = False
        base_configs = (("$3", "$3"), ("$2", "$2"), ("$2", "$3"))
        # sq frames: gcc 2.95.3's frame size depends on spill locals we
        # don't model analytically — emit a candidate per local count and
        # let the verifier pick (Addendum 48)
        for base, data in base_configs:
            try:
                CTX = Ctx(base)
                CTX.frame = frame_info
                CTX.sqjunk = sqjunk
                CTX.sq_ra = sq_ra
                CTX.sq_frame_map = sq_map if sq_frame else None
                CTX.saveraw = saveraw
                CTX.ext_scratch = ext_scratch
                CTX.extepi = extepi
                CTX.extepi_a = extepi_a
                CTX.extepi_tail = extepi_tail
                segs, alias = structure_local(stripped, va, size)
            except G.Stop as e:
                key = f"{base}/{data}: {e}"
                REJECT[key] = REJECT.get(key, 0) + 1
                continue
            if sq_frame:
                # Addendum 50: count used s-regs from the BODY INSNS
                # ($sN = 16-23; the C atoms mirror them 1:1), then solve
                # the 2.95.3 law K' = 16*(used+1) + align16(4n) for
                # K' == K_orig
                used = len(set(re.findall(r"\$s([0-7])\b",
                             " ".join(x.op_str for x in stripped))))
                area = K_sq - 16 * (used + 1)
                nb = (area // 4) if area >= 0 else 0
                nls = sorted({max(0, nb - 4), nb, nb + 4})
                if os.environ.get("SQDBG"):
                    print(f"SQDBG {va:08X} K={K_sq} used={used} nb={nb} nls={nls}", flush=True)
            else:
                nls = (None,)
                # Addendum EXT-SCRATCH-FRAME: with the ext scratch de-pinned
                # (global reg var, never saved), gcc may collapse the frame
                # entirely (leaf: no ra save, no callee-saved traffic).  The
                # original still allocates K — size gcc's frame with
                # volatile locals per the 2.96 law K' = 16 + align16(4n),
                # as a small candidate set to absorb law variance.
                if sq_frame is not None and ext_scratch and sq_ra is None:
                    nb = (K_sq - 16 + 3) // 4
                    nls = (None, max(0, nb - 1), nb, nb + 1)
            for nl in nls:
                CTX.sqlocals = nl
                # Addendum 65: leaf/SD frames ride the sq_frame tuple but
                # are 2.96-frame functions — add their comp_tag to the
                # candidate list so the verifier can pick it.
                ctags = sq_comps if (sq_frame and sq_frame[5]) else \
                    ((comp_tag,) if not sq_frame
                     else sq_comps + (comp_tag,))
                for ctag in ctags:
                    src = build_macro_source(va, macros_for(base, data), segs, CTX)
                    if _pin:
                        src = _pin(src)
                    # guard: gotos whose labels never got placed (nested
                    # decodes can swallow the address) would not compile
                    if any((l + ":") not in src
                           for l in set(re.findall(r"goto (SP_fe[0-9]+);", src))):
                        REJECT["unplaced-label"] = REJECT.get("unplaced-label", 0) + 1
                        if os.environ.get("ULDBG"):
                            miss = [l for l in set(re.findall(
                                r"goto (SP_fe[0-9]+);", src))
                                if (l + ":") not in src]
                            rev = {v: k for k, v in CTX.endlbl.items()}
                            det = ["%s@%08X" % (l, rev.get(l, 0))
                                   for l in miss]
                            print(f"ULDBG {va:08X} missing {det}",
                                  flush=True)
                        continue
                    spec.append(f"VA {va:08X}\nSIZE {size:X}\nCOMP {ctag}\nEND\n{src}---\n")
                    built_this = True
        if built_this:
            built += 1
        if built >= maxfuncs:
            break
    print(f"widen-fn scanned {scanned}, macro-built {built} (x2 bases)")
    coarse = Counter()
    for kk, v in REJECT.items():
        coarse[kk.split("@")[0].split(":")[-1] if "@" in kk else kk] += v
    print("rejects(coarse):", ", ".join(f"{k}={v}" for k, v in
          coarse.most_common(14)))
    cold = sorted(kk for kk in REJECT if "store-cold-val@" in kk)
    for kk in cold[:6]:
        print("  cold:", kk)
    sp = sorted(kk for kk in REJECT if "sp-store@" in kk or "store-base@" in kk)
    for kk in sp[:6]:
        print("  base:", kk)
    open(f"{ROOT}/pilots/spec_macro2.txt", "w").write("".join(spec))
    if not spec:
        return
    r = subprocess.run(["python3", f"{ROOT}/pilots/install_wins2.py",
                        f"{ROOT}/pilots/spec_macro2.txt"],
                       capture_output=True, text=True)
    ver = re.findall(r"VERIFIED (func_[0-9A-F]{8}) \[[^]]+\]: (MATCH(?:\+PAD)?)", r.stdout)
    rej = re.findall(r"REJECT (func_[0-9A-F]{8}) \[[^]]+\]: (.*)", r.stdout)
    print(f"VERIFIED {len(ver)}, REJECTED {len(rej)}")
    for w, v in sorted(set(ver)):
        print(f"WIN {w} {v}")
    rc = Counter(m.split(":")[0][:44] for _, m in rej)
    for kk, v in rc.most_common(8):
        print(f"  rej {v:3d}  {kk}")


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Local port of frame_census2.py — runs without ro9_original.bin by
disassembling directly from the .word lines in asm/ro9/*.s.

Census of the frame-reject pool: unmatched, non-widen, <=1536B functions
with $sp traffic that strip_call_frame cannot strip.  For each: frame size
K, saved-register set, and every sp-relative access OUTSIDE the standard
prologue/epilogue, grouped so the generator's frame model can target the
dominant shape.
"""
import collections
import glob
import os
import re
import sys

from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS64, CS_MODE_LITTLE_ENDIAN

HERE = os.path.dirname(os.path.abspath(__file__))
ASM = os.path.normpath(os.path.join(HERE, "..", "..", "asm", "ro9"))
MATCHED = os.path.normpath(os.path.join(HERE, "..", "..", "src", "ro9", "matched.txt"))

md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS64 + CS_MODE_LITTLE_ENDIAN)

REG = {1: "at", 2: "v0", 3: "v1", 4: "a0", 5: "a1", 6: "a2", 7: "a3",
       8: "t0", 9: "t1", 10: "t2", 11: "t3", 12: "t4", 13: "t5", 14: "t6", 15: "t7",
       16: "s0", 17: "s1", 18: "s2", 19: "s3", 20: "s4", 21: "s5", 22: "s6", 23: "s7",
       24: "t8", 25: "t9", 28: "gp", 29: "sp", 30: "fp", 31: "ra"}

WIDEN = {"dsll", "dsra", "dsrl", "dsll32", "dsra32", "dsrl32"}

# gate-30 wins not yet in the local matched.txt snapshot
EXTRA_MATCHED = {
    "func_002D75D0", "func_00336920", "func_0037AF50", "func_00473BE0",
    "func_004AA280", "func_004EE730", "func_0057D4B0", "func_0057D630",
}


def rname(tok):
    if tok == "zero":
        return 0
    for n, s in REG.items():
        if s == tok:
            return n
    return None


def toks_of(ins):
    raw = ins.op_str.replace(",", " ").split()
    out = []
    for p in raw:
        if p.startswith("$"):
            out.append(("r", p[1:]))
        elif "(" in p:
            off, _, reg = p.partition("(")
            try:
                o = int(off, 0) if off else 0
            except ValueError:
                out.append(("m", None, reg.rstrip(")").lstrip("$")))
                continue
            out.append(("m", o, reg.rstrip(")").lstrip("$")))
        else:
            out.append(("i", p))
    return out


def s16(v):
    if v > 0xFFFF:
        v -= 0x100000000
    if v >= 0x8000:
        v -= 0x10000
    return v


def load_insns_local(path):
    """Disassemble straight from the .word encodings in the .s file."""
    va = None
    words = []
    for l in open(path):
        ls = l.strip()
        if not ls.startswith(".word"):
            continue
        parts = ls.split()
        try:
            words.append(int(parts[1], 16))
        except (IndexError, ValueError):
            continue
        if va is None:
            m = re.search(r"#\s*0x([0-9A-Fa-f]+)", ls)
            if m:
                va = int(m.group(1), 16)
    blob = b"".join(w.to_bytes(4, "little") for w in words)
    return va, len(words) * 4, list(md.disasm(blob, va))


def strip_call_frame(insns):
    """gen_c_family4's rule: the ONLY stack traffic is the standard call
    frame (addiu -K; sd ra,X(sp); ...; ld ra,X(sp); addiu +K; jr ra)."""
    idx = [k for k, x in enumerate(insns) if "$sp" in x.op_str]
    if len(idx) != 4:
        return None
    p1, p2, e1, e2 = idx
    if p1 != 0 or p2 != 1 or e2 <= e1 or e1 + 1 != e2:
        return None
    t1 = insns[p1].op_str.replace(" ", "").split(",")
    t2 = insns[e2].op_str.replace(" ", "").split(",")
    if insns[p1].mnemonic != "addiu" or t1[:2] != ["$sp", "$sp"]:
        return None
    if insns[e2].mnemonic != "addiu" or t2[:2] != ["$sp", "$sp"]:
        return None
    try:
        k = int(t1[2], 0)
        k2 = int(t2[2], 0)
    except ValueError:
        return None
    if k >= 0 or k2 != -k:
        return None
    if insns[p2].mnemonic != "sd" or "$ra" not in insns[p2].op_str:
        return None
    if insns[e1].mnemonic != "ld" or "$ra" not in insns[e1].op_str:
        return None
    if insns[e1].op_str != insns[p2].op_str:
        return None
    if e2 + 1 >= len(insns) or insns[e2 + 1].mnemonic != "jr" \
            or "$ra" not in insns[e2 + 1].op_str:
        return None
    if any(x.mnemonic != "nop" for x in insns[e2 + 2:]):
        return None
    return insns[2:e1] + [insns[e2 + 1]]


def frame_shape(insns):
    """Parse the standard prologue/epilogue; return (K, saved, extra list).

    Substring checks run on ins.op_str; toks_of is used only for structured
    access (t[0][1] = register name string, t[1] = ("m", off, basereg)).
    """
    K = None
    saved = []
    pro = 0
    i = 0
    while i < len(insns):
        ins = insns[i]
        m = ins.mnemonic
        ops = ins.op_str.replace(" ", "")
        t = toks_of(ins)
        if m == "addiu" and ops.startswith("$sp,$sp") and len(t) >= 3:
            try:
                K = -s16(int(t[2][1], 0))
            except ValueError:
                return None
            pro += 1
            i += 1
            break
        if m == "sd" and "$ra" in ops and ops.endswith("(sp)"):
            saved.append("ra")
            pro += 1
            i += 1
            continue
        if m == "sd" and ops.endswith("(sp)"):
            r = "$" + str(t[0][1])
            mm = re.match(r"^\$(s[0-7]|fp|gp)$", r)
            if not mm:
                return None
            saved.append(r[1:])
            pro += 1
            i += 1
            continue
        if m in ("sd", "sw") and ("$gp" in ops or "$fp" in ops):
            pro += 1
            i += 1
            continue
        break
    if K is None:
        return None
    extra = []
    body = insns[pro:]
    for ins in body:
        m = ins.mnemonic
        ops = ins.op_str.replace(" ", "")
        t = toks_of(ins)
        if len(t) < 2:
            continue
        if m in ("sd", "sw") and "$ra" in ops and ops.endswith("(sp)"):
            continue
        if m in ("ld", "lw") and "$ra" in ops and ops.endswith("(sp)"):
            continue
        if m in ("ld", "lw") and ops.endswith("(sp)"):
            r = "$" + str(t[0][1])
            if re.match(r"^\$(s[0-7]|fp|gp|ra)$", r):
                continue
            extra.append(("ld:" + r, ins.address, ops))
        elif m in ("sd", "sw", "sb", "sh") and ops.endswith("(sp)"):
            r = "$" + str(t[0][1])
            mm = re.match(r"^\$(s[0-7]|fp|gp|ra)$", r)
            if mm and m == "sd":
                continue
            extra.append((m + ":" + r, ins.address, ops))
        elif m == "addiu" and ops.startswith("$sp,$sp") and len(t) >= 3:
            try:
                if s16(int(t[2][1], 0)) > 0:
                    continue
            except ValueError:
                pass
            extra.append(("sub-sp", ins.address, ops))
    return (K, tuple(saved), extra)


def main():
    matched = set(l.strip().split(":")[0].split("@")[0]
                  for l in open(MATCHED) if l.strip())
    matched |= EXTRA_MATCHED

    shapes = collections.Counter()
    extra_kinds = collections.Counter()
    examples = {}
    prologue_dump = {}

    for s in sorted(glob.glob(os.path.join(ASM, "func_*.s"))):
        stem = os.path.basename(s)[:-2]
        if stem in matched:
            continue
        try:
            va, size, insns = load_insns_local(s)
        except FileNotFoundError:
            continue
        if va is None or size == 0 or len(insns) == 0:
            continue
        if size > 1536:
            continue
        if any(i.mnemonic in WIDEN for i in insns):
            continue
        if len(insns) < size // 4:
            continue
        if "$sp" not in " ".join(i.op_str for i in insns):
            continue
        if strip_call_frame(insns) is not None:
            shapes["standard-frame(strip-ok)"] += 1
            continue
        fs = frame_shape(insns)
        if fs is None:
            shapes["unparsed-prologue"] += 1
            examples.setdefault("unparsed-prologue", []).append(stem)
            continue
        K, saved, extra = fs
        key = f"K={K} saved={'+'.join(saved) or '-'} extra={len(extra)}"
        shapes[key] += 1
        if extra:
            for kind, addr, off in extra:
                extra_kinds[f"{kind} {off}"] += 1
        examples.setdefault(key, []).append(stem)
        if key not in prologue_dump:
            pro = len(insns) - len(insns)  # placeholder; dump first 10 insns
            prologue_dump[key] = [f"  {i.address:08X}: {i.mnemonic} {i.op_str}"
                                  for i in insns[:10]]

    print("=== frame shapes (unmatched non-widen <=1536B, strip-rejected) ===")
    for k, v in shapes.most_common(30):
        print(f"{v:5d}  {k}   e.g. {examples.get(k, [])[:3]}")
    print("=== extra sp-traffic kinds ===")
    for k, v in extra_kinds.most_common(24):
        print(f"{v:5d}  {k}")
    print("=== sample prologues (top 8 shapes) ===")
    for k, _ in shapes.most_common(8):
        if k.startswith("standard"):
            continue
        print(f"--- {k}")
        for line in prologue_dump.get(k, []):
            print(line)


if __name__ == "__main__":
    main()

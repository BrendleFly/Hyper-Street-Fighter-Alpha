#!/usr/bin/env python3
"""Census v2 of gen_macro2's frame-reject pool (REJECT["frame"]).

Replicates the widen-lane scan locally WITHOUT ro9_original.bin: the .s
files under asm/ro9/ carry the raw .word encodings, so load_insns_full is
re-implemented over those.  For every unmatched function in the window it
runs the same three strippers in the same order (strip_sq_frame,
G.strip_call_frame, strip_frame_align) and, for the frame rejects,
diagnoses WHICH predicate failed and WHY, then groups by prologue shape.

Usage: python3 frame_census_v2.py [maxbytes=3000]
"""
import collections
import glob
import os
import re
import struct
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

REG_NAMES = ["zero", "at", "v0", "v1", "a0", "a1", "a2", "a3",
             "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7",
             "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7",
             "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra"]

EXTRA_MATCHED = {
    "func_002D75D0", "func_00336920", "func_0037AF50", "func_00473BE0",
    "func_004AA280", "func_004EE730", "func_0057D4B0", "func_0057D630",
}

FRAME_RECIPES = {
    (48, 32): ["u64", "u32", "u32", "u32"],
    (32, 16): ["u64", "u32"],
    (64, 48): ["u64", "u32", "u32", "u32", "u32", "u32", "u32", "u32",
               "u32"],
}


class Pseudo:
    def __init__(self, mn, op_str, address):
        self.mnemonic = mn
        self.op_str = op_str
        self.address = address
        self.bytes = b""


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
                o = None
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


def imm(x):
    return x if isinstance(x, int) else int(x, 0)


def load_insns_full(path):
    """gen_macro2.load_insns_full over .s .word lines (no img needed)."""
    va = None
    words = []
    for l in open(path):
        ls = l.strip()
        if not ls.startswith(".word"):
            continue
        parts = ls.split()
        try:
            w = int(parts[1], 16)
        except (IndexError, ValueError):
            continue
        words.append(w)
        if va is None:
            m = re.search(r"#\s*0x([0-9A-Fa-f]+)", ls)
            if m:
                va = int(m.group(1), 16)
    if va is None:
        return None, 0, []
    img = b"".join(w.to_bytes(4, "little") for w in words)
    n = len(words)
    insns = []
    k = 0
    while k + 4 <= len(img):
        good = []
        for j, i in enumerate(md.disasm(img[k:], va + k)):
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
            immv = w & 0xFFFF
            if immv >= 0x8000:
                immv -= 0x10000
            mn = "lq" if op == 0x1B else "sq"
            insns.append(Pseudo(
                mn, "$%s, %#x($%s)" % (REG_NAMES[rt], immv, REG_NAMES[rs]),
                va + k))
            k += 4
        else:
            break
    return va, n * 4, insns


def strip_call_frame(insns):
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


def strip_frame_align(insns):
    SP = 29
    if len(insns) < 8:
        return None
    t0 = toks_of(insns[0])
    if insns[0].mnemonic != "addiu" or rname(t0[0][1]) != SP \
            or rname(t0[1][1]) != SP:
        return None
    K = -s16(imm(t0[2][1]))
    t1 = toks_of(insns[1])
    if insns[1].mnemonic != "sd" or rname(t1[1][2]) != SP:
        return None
    RO = imm(t1[1][1])
    junk = []
    k = 2
    while k < len(insns) and insns[k].mnemonic in ("addu.qb", "ext", "sq") \
            and SP in [rname(x[1]) for x in toks_of(insns[k]) if x[0] == "r"]:
        junk.append(insns[k])
        k += 1
    if not junk or (K, RO) not in FRAME_RECIPES:
        return None
    touches = [n for n, x in enumerate(insns) if "$sp" in x.op_str]
    if len(touches) != 2 + len(junk) + 2:
        return None
    e1 = touches[-2]
    e2 = touches[-1]
    if insns[e1].mnemonic != "ld" or "$ra" not in insns[e1].op_str:
        return None
    if insns[e2].mnemonic != "addiu":
        return None
    t2 = toks_of(insns[e2])
    if rname(t2[0][1]) != SP or rname(t2[1][1]) != SP:
        return None
    if imm(t2[2][1]) != K:
        return None
    if e2 + 1 >= len(insns) or insns[e2 + 1].mnemonic != "jr" \
            or "$ra" not in insns[e2 + 1].op_str:
        return None
    body = insns[2 + len(junk):e1] + [insns[e2 + 1]]
    return body, K, RO, junk


def strip_sq_frame(insns):
    SP = 29
    if len(insns) < 10:
        return None
    t0 = toks_of(insns[0])
    if insns[0].mnemonic != "addiu" or rname(t0[0][1]) != SP \
            or rname(t0[1][1]) != SP:
        return None
    K = -s16(imm(t0[2][1]))

    def junky(x):
        return x.mnemonic in ("addu.qb", "subu.qb", "ext") \
            and "$sp" in x.op_str

    k = 1
    ra_off = None
    if insns[k].mnemonic == "sd" and "$ra" in insns[k].op_str:
        tt = toks_of(insns[k])
        ra_off = imm(tt[1][1])
        k += 1
    run = []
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
    t2 = toks_of(insns[m - 1])
    if insns[m - 1].mnemonic != "addiu" or rname(t2[0][1]) != SP:
        return None
    if s16(imm(t2[2][1])) != K:
        return None
    m -= 1
    tail = []
    while m > pro and insns[m - 1].mnemonic in ("lq", "ld", "sq") \
            and "$sp" in insns[m - 1].op_str:
        m -= 1
    while m > pro and junky(insns[m - 1]):
        tail.append(insns[m - 1])
        m -= 1
    body = insns[pro:m] + [insns[jr_idx]]
    if any("$sp" in x.op_str for x in body[:-1]):
        return None
    used = set(re.findall(r"\$s([0-7])\b",
                          " ".join(x.op_str for x in body)))
    dead = [x for kk, x in run if kk == "sq"
            and re.match(r"\$s([0-7])\b", x.op_str)
            and re.match(r"\$s([0-7])\b", x.op_str).group(1) not in used]
    if dead:
        n_sq -= len(dead)
        junk = [x for kk, x in run
                if kk == "junk" or (kk == "sq" and x in dead)] + tail
    else:
        junk = junk + tail
    if n_sq < 2:
        return None
    pro_insns = insns[:pro]
    epi_insns = insns[m:jr_idx + 2]
    return (body, K, "ee-gcc2.95.3-114", junk, ra_off, n_sq,
            pro_insns, epi_insns)


# ----------------------------- diagnostics -----------------------------

def sq_fail_reason(insns):
    """Why did strip_sq_frame say no?  First matching reason."""
    SP = 29
    if len(insns) < 10:
        return "sq:len<10"
    t0 = toks_of(insns[0])
    if insns[0].mnemonic != "addiu" or rname(t0[0][1]) != SP \
            or rname(t0[1][1]) != SP:
        return "sq:no-addiu-sp"
    k = 1
    if insns[k].mnemonic == "sd" and "$ra" in insns[k].op_str:
        k += 1
    run = []
    while k < len(insns):
        x = insns[k]
        if x.mnemonic == "sq" and "$sp" in x.op_str:
            run.append("sq")
        elif x.mnemonic in ("addu.qb", "subu.qb", "ext") and "$sp" in x.op_str:
            run.append("junk")
        else:
            break
        k += 1
    n_sq = run.count("sq")
    if n_sq < 2:
        return "sq:no-sq-run(n=%d)" % n_sq
    pro = k
    m = len(insns)
    while m > pro and insns[m - 1].mnemonic == "nop":
        m -= 1
    if insns[m - 1].mnemonic != "jr" or "$ra" not in insns[m - 1].op_str:
        return "sq:no-jr-tail"
    m -= 1
    t2 = toks_of(insns[m - 1])
    if insns[m - 1].mnemonic != "addiu" or rname(t2[0][1]) != SP:
        return "sq:no-addiu-epi"
    m -= 1
    while m > pro and insns[m - 1].mnemonic in ("lq", "ld", "sq") \
            and "$sp" in insns[m - 1].op_str:
        m -= 1
    while m > pro and insns[m - 1].mnemonic in ("addu.qb", "subu.qb", "ext") \
            and "$sp" in insns[m - 1].op_str:
        m -= 1
    body = insns[pro:m] + [insns[len(insns) - (len(insns) - 1 - (m - 1))]]
    # simpler: body excludes epilogue; check sp touches strictly
    body = insns[pro:m]
    n_body_sp = sum(1 for x in body if "$sp" in x.op_str)
    if n_body_sp:
        return "sq:body-sp-touch(%d)" % n_body_sp
    return "sq:dead-split<2"


def align_fail_reason(insns):
    SP = 29
    if len(insns) < 8:
        return "al:len<8"
    t0 = toks_of(insns[0])
    if insns[0].mnemonic != "addiu" or rname(t0[0][1]) != SP \
            or rname(t0[1][1]) != SP:
        return "al:no-addiu-sp"
    K = -s16(imm(t0[2][1]))
    t1 = toks_of(insns[1])
    if insns[1].mnemonic != "sd" or rname(t1[1][2]) != SP:
        return "al:no-sd-ra-second"
    RO = imm(t1[1][1])
    k = 2
    njunk = 0
    while k < len(insns) and insns[k].mnemonic in ("addu.qb", "ext", "sq") \
            and SP in [rname(x[1]) for x in toks_of(insns[k]) if x[0] == "r"]:
        njunk += 1
        k += 1
    if njunk == 0:
        return "al:no-junk-run"
    if (K, RO) not in FRAME_RECIPES:
        return "al:recipe-miss(K=%d,RO=%d)" % (K, RO)
    touches = [n for n, x in enumerate(insns) if "$sp" in x.op_str]
    if len(touches) != 2 + njunk + 2:
        return "al:touch-count(%d!=%d)" % (len(touches), 2 + njunk + 2)
    return "al:epi-shape"


def main():
    maxbytes = int(sys.argv[1]) if len(sys.argv) > 1 else 3000
    matched = set(l.strip().split(":")[0].split("@")[0]
                  for l in open(MATCHED) if l.strip())
    matched |= EXTRA_MATCHED

    lane = collections.Counter()
    fail = collections.Counter()
    shapes = collections.Counter()
    examples = collections.defaultdict(list)
    dumps = {}

    for s in sorted(glob.glob(os.path.join(ASM, "func_*.s"))):
        stem = os.path.basename(s)[:-2]
        if stem in matched:
            continue
        va, size, insns = load_insns_full(s)
        if va is None or size == 0:
            continue
        if size > maxbytes:
            continue
        if len(insns) < size // 4:
            lane["mmi-truncated"] += 1
            continue
        # widen lane membership irrelevant now (NOWIDEN=1 default)
        sq_frame = strip_sq_frame(insns)
        if sq_frame is not None:
            lane["sq-lane-ok"] += 1
            continue
        if strip_call_frame(insns) is not None:
            lane["standard-ok"] += 1
            continue
        if strip_frame_align(insns) is not None:
            lane["align-ok"] += 1
            continue
        lane["FRAME-REJECT"] += 1
        r1 = sq_fail_reason(insns)
        r2 = align_fail_reason(insns)
        fail[f"{r1} | {r2}"] += 1
        # prologue shape key
        kws = []
        for x in insns[:6]:
            kws.append(x.mnemonic)
        key = " ".join(kws)
        shapes[key] += 1
        if len(examples[key]) < 3:
            examples[key].append(stem)
        if key not in dumps:
            dumps[key] = [f"  {x.address:08X}: {x.mnemonic} {x.op_str}"
                          for x in insns[:12]]

    print(f"=== lane histogram (unmatched, <= {maxbytes}B, sq-aware decode) ===")
    for k, v in lane.most_common():
        print(f"{v:5d}  {k}")
    print("=== frame-reject failure-reason pairs (sq | align) ===")
    for k, v in fail.most_common(30):
        print(f"{v:5d}  {k}")
    print("=== frame-reject prologue mnemonic shapes (top 15) ===")
    for k, v in shapes.most_common(15):
        print(f"{v:5d}  {k}   e.g. {examples[k]}")
    print("=== sample dumps (top 6 shapes) ===")
    for k, _ in shapes.most_common(6):
        print(f"--- {k}")
        for line in dumps[k]:
            print(line)


if __name__ == "__main__":
    main()

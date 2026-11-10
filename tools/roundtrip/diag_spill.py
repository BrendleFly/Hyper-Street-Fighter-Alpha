#!/usr/bin/env python3
"""Diagnose one A62 spill candidate: compile via install_wins2's own
verify() route, then side-by-side disassemble built vs original bytes,
printing from the first divergence.  Run ON build-box:
    python3 diag_spill.py [va_hex]
"""
import re
import sys

sys.path.insert(0, "/home/user/sfzfg/roundtrip/pilots")
from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS64, CS_MODE_LITTLE_ENDIAN
import install_wins2 as IW

want = int(sys.argv[1], 16) if len(sys.argv) > 1 else None

spec = open("/home/user/sfzfg/roundtrip/pilots/spec_macro2.txt").read()
md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS64 + CS_MODE_LITTLE_ENDIAN)

for b in spec.split("---\n"):
    m = re.match(r"VA ([0-9A-F]{8})\nSIZE ([0-9A-F]+)\nCOMP (\S+)\nEND\n", b)
    if not m:
        continue
    va = int(m.group(1), 16)
    size = int(m.group(2), 16)
    comp = m.group(3)
    src = b[m.end():]
    if want is not None and va != want:
        continue
    tag = "diag%08X" % va
    ok, msg = IW.verify(va, size, comp, src, tag)
    print(f"candidate {va:08X} comp={comp} size={size}: verify={ok} ({msg})")

    got = open(f"/tmp/{tag}.bin", "rb").read()
    tgt = IW.img[va - 0x1F0000: va - 0x1F0000 + size]
    ndiff = sum(1 for x, (a, bb) in enumerate(zip(got, tgt)) if a != bb)
    print(f"len(got)={len(got)} len(tgt)={len(tgt)} ndiff={ndiff}")
    first = None
    for k in range(min(len(got), len(tgt))):
        if got[k] != tgt[k]:
            first = k
            break
    if first is None:
        first = 0
    start = (first // 4) * 4
    lo = max(0, start - 8 * 4)
    hi = min(min(len(got), len(tgt)), start + 26 * 4)
    gb = list(md.disasm(got[lo:hi], va + lo))
    tb = list(md.disasm(tgt[lo:hi], va + lo))
    print(f"--- side by side (first diff at byte {first:#x} = insn "
          f"{first // 4}) BUILT | ORIGINAL")
    for i in range(max(len(gb), len(tb))):
        g = f"{gb[i].address:08X}: {gb[i].mnemonic} {gb[i].op_str}" \
            if i < len(gb) else ""
        t = f"{tb[i].address:08X}: {tb[i].mnemonic} {tb[i].op_str}" \
            if i < len(tb) else ""
        mark = "  <<<" if g.split(": ", 1)[-1] != t.split(": ", 1)[-1] else ""
        print(f"{g:42s} | {t}{mark}")
    break

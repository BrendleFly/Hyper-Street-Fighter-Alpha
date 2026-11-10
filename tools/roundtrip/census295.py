#!/usr/bin/env python3
"""Addendum-54 census: verify every COMP ee-gcc2.95* block of spec_macro2.txt
through the COMP-aware route (wibo + 2.95.3-114) and histogram the residual
byte diffs.  Mirrors blkdiff.py's compile loop; writes rows to
/tmp/census295_rows.txt (VA comp ndiff gotsize wantsize) and prints the
histogram + the 25 smallest distinct functions.
Usage: census295.py"""
import re
import struct
import subprocess
import sys
from collections import Counter

sys.path.insert(0, "/home/user/sfzfg/roundtrip/pilots")
from install_wins2 import undefined_symbols, sym_addr

ROOT = "/home/user/sfzfg/roundtrip"
CC = ["/home/user/sfzfg/tools/wibo",
      "/home/user/sfzfg/compilers/ee-gcc2.95.3-114/bin/ee-gcc.exe"]

img = open(f"{ROOT}/ro9_original.bin", "rb").read()
spec = open(f"{ROOT}/pilots/spec_macro2.txt").read()

rows = []
hist = Counter()
best = {}
n = 0
for blk in spec.split("---\n"):
    m = re.match(r"VA ([0-9A-F]{8})\nSIZE ([0-9A-F]+)\nCOMP (\S+)\nEND\n(.*)",
                 blk, re.S)
    if not m or not m.group(3).startswith("ee-gcc2.95"):
        continue
    n += 1
    va = int(m.group(1), 16)
    size = int(m.group(2), 16)
    comp = m.group(3)
    src = m.group(4)
    open("/tmp/c295.c", "w").write(src)
    r = subprocess.run(CC + ["-O1", "-fno-delayed-branch", "-S", "-o",
                       "/tmp/c295.s", "/tmp/c295.c"],
                       capture_output=True, text=True)
    if r.returncode != 0:
        rows.append((m.group(1), comp, "CCFAIL"))
        continue
    import gcc_try
    gcc_try.postprocess_s("/tmp/c295.s")
    r = subprocess.run(["mipsel-linux-gnu-as", "-EL", "-march=r5900",
                        "-mabi=eabi", "-G", "128", "-o", "/tmp/c295.o",
                        "/tmp/c295.s"], capture_output=True, text=True)
    if r.returncode != 0:
        rows.append((m.group(1), comp, "ASFAIL"))
        continue
    subprocess.run(["mipsel-linux-gnu-objcopy", "-R", ".reginfo", "-R",
                    ".MIPS.abiflags", "-R", ".pdr", "-R", ".gnu.attributes",
                    "/tmp/c295.o", "/tmp/c295.o"], check=False)
    defs = []
    for s in undefined_symbols("/tmp/c295.o"):
        defs += ["--defsym", f"{s}=0x{sym_addr(s):x}"]
    open("/tmp/c295.ld", "w").write(
        f"SECTIONS {{ . = 0x{va:08X}; .text : {{ /tmp/c295.o(.text) }} }}\n")
    r = subprocess.run(["mipsel-linux-gnu-ld", "-T", "/tmp/c295.ld", "-o",
                        "/tmp/c295.elf"] + defs, capture_output=True, text=True)
    if r.returncode != 0:
        rows.append((m.group(1), comp, "LDFAIL"))
        continue
    subprocess.run(["mipsel-linux-gnu-objcopy", "-O", "binary", "/tmp/c295.elf",
                    "/tmp/c295.bin"], check=False)
    got = open("/tmp/c295.bin", "rb").read()
    tgt = img[va - 0x1F0000: va - 0x1F0000 + size]
    if got == tgt:
        rows.append((m.group(1), comp, "MATCH"))
        continue
    nd = sum(1 for a, b in zip(got, tgt) if a != b)
    rows.append((m.group(1), comp, str(nd)))
    hist[min(nd, 200)] += 1
    full = "func_" + m.group(1)
    if full not in best or nd < best[full][0]:
        best[full] = (nd, comp, size, len(got))

with open("/tmp/census295_rows.txt", "w") as f:
    for r in rows:
        f.write(" ".join(map(str, r)) + "\n")

print(f"blocks: {n}")
print(f"best-per-function diff histogram (capped 200):")
for k in sorted(hist):
    print(f"  {k:4d} B : {hist[k]}")
small = sorted(((v[0], k, v[1]) for k, v in best.items()))[:25]
print("25 smallest distinct:")
for nb, full, comp in small:
    print(f"  {nb:4d} B  {full}  [{comp}]")

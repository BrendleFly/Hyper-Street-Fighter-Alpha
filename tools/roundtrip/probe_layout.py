#!/usr/bin/env python3
"""Layout probe for the tiny-then/huge-else flip (Addendum 57).
Takes the goto-join candidate of a VA from spec_macro2.txt, applies small
C-shape edits, compiles each with the block's own compiler, and reports the
first branch layout (beq-if-false inline = ORIGINAL; bne-if-true = FLIPPED).
Usage: probe_layout.py <VAhex>"""
import re
import subprocess
import sys

ROOT = "/home/user/sfzfg/roundtrip"
CDIR = "/home/user/sfzfg/compilers"
WIBO = "/home/user/sfzfg/tools/wibo"
CC295 = WIBO + " " + CDIR + "/ee-gcc2.95.3-114/bin/ee-gcc.exe"
CC296 = CDIR + "/ee-gcc2.96/bin/ee-gcc"

va = sys.argv[1]
spec = open(f"{ROOT}/pilots/spec_macro2.txt").read()
src = comp = None
for blk in spec.split("---\n"):
    m = re.match(r"VA ([0-9A-F]{8})\nSIZE (\S+)\nCOMP (\S+)\nEND\n(.*)", blk, re.S)
    if m and m.group(1) == va and "goto SP_fe" in m.group(4):
        src, comp = m.group(4), m.group(3)
        break
if src is None:
    sys.exit("no goto-join candidate for " + va)

def compile_and_head(text, tag):
    open("/tmp/pl.c", "w").write(text)
    cc = CC295 if "2.95" in comp else CC296
    cmd = cc.split() + ["-O1", "-fno-delayed-branch", "-S", "-o", "/tmp/pl.s", "/tmp/pl.c"]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        return f"{tag}: COMPILE FAIL {r.stderr[:120]}"
    lines = open("/tmp/pl.s").read().splitlines()
    firsts = []
    for ln in lines:
        s = ln.strip().replace("\t", " ")
        if s.startswith("bne ") or s.startswith("beq ") or s.startswith("jal "):
            firsts.append(s.split()[0] + " " + s.split()[1])
        if len(firsts) >= 3:
            break
    verdict = "ORIGINAL" if firsts and firsts[0].startswith("beq ") else \
              ("FLIPPED" if firsts and firsts[0].startswith("bne ") else "?")
    return f"{tag}: {verdict}  {' | '.join(firsts)}"

print(compile_and_head(src, "base"))

# v1: memory barrier before the goto
v1 = src.replace("        goto SP_fe", "        __asm__ volatile(\"\" : : : \"memory\");\n        goto SP_fe")
print(compile_and_head(v1, "membar-goto"))

# v2: condition copied to a fresh register-asm var
v2 = src.replace("    if (SP_r2) {",
                 '    { register u32 _cc asm("$2") = SP_r2; if (_cc) {')
print(compile_and_head(v2, "fresh-cond"))

# v3: plain (non-register) condition variable
v3 = src.replace("    if (SP_r2) {", "    { u32 _cc = SP_r2; if (_cc) {")
print(compile_and_head(v3, "plain-cond"))

# v4: swap arms with negated condition (arms swapped textually)
m = re.search(r"    if \(SP_r2\) \{\n(.*?)\n    \} else \{\n(.*?)\n    \}\n", src, re.S)
if m:
    v4 = src[:m.start()] + "    if (!SP_r2) {\n" + m.group(2) + "\n    } else {\n" + m.group(1) + "\n    }\n" + src[m.end():]
    print(compile_and_head(v4, "swapped-arms"))
else:
    print("swapped-arms: (regex miss)")

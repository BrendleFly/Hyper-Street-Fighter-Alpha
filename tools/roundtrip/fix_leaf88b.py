#!/usr/bin/env python3
"""Re-index strip_leaf_frame tail checks after the trailing-nop strip.
Run from anywhere with the repo present."""
p = (r"C:\Users\user\Documents\ZCode\PS2_Decomp"
     r"\SFZFG Decomp Project\tools\roundtrip\gen_macro2.py")
txt = open(p, encoding="utf-8").read()
BS = chr(92)
pairs = [
    ("te = G.toks_of(insns[n - 3])",
     "te = G.toks_of(insns[n - 2])"),
    ('if insns[n - 3].mnemonic == "addiu"',
     'if insns[n - 2].mnemonic == "addiu"'),
    ('elif insns[n - 3].mnemonic in ("ld", "lq") ' + BS,
     'elif insns[n - 2].mnemonic in ("ld", "lq") ' + BS),
    ('and "$ra" in insns[n - 3].op_str ' + BS,
     'and "$ra" in insns[n - 2].op_str ' + BS),
    ('and "$sp" in insns[n - 3].op_str:',
     'and "$sp" in insns[n - 2].op_str:'),
    ('elif insns[n - 3].mnemonic not in ("ld", "lq", "addiu") ' + BS,
     'elif insns[n - 2].mnemonic not in ("ld", "lq", "addiu") ' + BS),
    ('and "$sp" not in insns[n - 3].op_str:',
     'and "$sp" not in insns[n - 2].op_str:'),
    ("    m = n - 3                       # before the epilogue addiu",
     "    m = n - 2                       # before the epilogue addiu"),
]
for a, b in pairs:
    assert a in txt, "missing: " + a
    txt = txt.replace(a, b, 1)
open(p, "w", encoding="utf-8").write(txt)
print("PATCHED-2")

#!/usr/bin/env python3
"""Addendum 92b: ALL sp-relative delay insns route through the spill
hooks (lw/lq/sw/sq/sb/sh/lb/lh/lbu/lhu all have hooks; negative
addiu-sp rejects inside decode_run).  Rejects kept: branches/jumps,
writes to $sp/$ra."""
p = (r"C:\Users\user\Documents\ZCode\PS2_Decomp"
     r"\SFZFG Decomp Project\tools\roundtrip\gen_macro2.py")
txt = open(p, encoding="utf-8").read()

old = '''                    bad = (di.mnemonic in G.BRANCH_OPS
                           or di.mnemonic in ("beq", "bne", "j", "b",
                                              "jr", "jal", "jalr")
                           or ("$sp" in di.op_str
                               and di.mnemonic not in ("sq", "lq"))
                           or ddst == 31)'''
new = '''                    bad = (di.mnemonic in G.BRANCH_OPS
                           or di.mnemonic in ("beq", "bne", "j", "b",
                                              "jr", "jal", "jalr")
                           or ddst in (29, 31))'''
assert old in txt, "A92 guard anchor missing"
open(p, "w", encoding="utf-8").write(txt.replace(old, new, 1))
print("A92b-APPLIED")

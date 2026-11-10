#!/usr/bin/env python3
"""Addendum 92c v2 (exact committed text): the BRANCH-path delay guard
drops the blanket sp rejection — only writes to $sp/$ra reject."""
p = (r"C:\Users\user\Documents\ZCode\PS2_Decomp"
     r"\SFZFG Decomp Project\tools\roundtrip\gen_macro2.py")
txt = open(p, encoding="utf-8").read()

old = '''                    if "$sp" in di.op_str and di.mnemonic not in \\
                            ("sq", "lq"):
                        # Addendum 91: sq/lq delay insns are spill
                        # traffic — the spill hooks decode them; other
                        # sp-relative delay insns (frame manipulation)
                        # still reject.
                        raise G.Stop(f"delay-slot@{ins.address:08X}")'''
new = '''                    if ddst in (29, 31):
                        # Addendum 92c: the blanket sp rejection is
                        # dropped — the spill hooks decode all
                        # sp-relative delay traffic; only WRITES to
                        # $sp/$ra still reject (frame manipulation).
                        raise G.Stop(f"delay-slot@{ins.address:08X}")'''
assert old in txt, "guard anchor missing"
open(p, "w", encoding="utf-8").write(txt.replace(old, new, 1))
print("A92c-APPLIED")

#!/usr/bin/env python3
"""Addendum 91 v2: allow sq/lq delay slots (exact committed text)."""
p = (r"C:\Users\user\Documents\ZCode\PS2_Decomp"
     r"\SFZFG Decomp Project\tools\roundtrip\gen_macro2.py")
txt = open(p, encoding="utf-8").read()

old = '''                    if di.mnemonic in G.BRANCH_OPS or di.mnemonic in (
                            "beq", "bne", "j", "b", "jr", "jal", "jalr") \\
                            or "$sp" in di.op_str:
                        raise G.Stop(f"delay-slot@{ins.address:08X}")'''
new = '''                    if di.mnemonic in G.BRANCH_OPS or di.mnemonic in (
                            "beq", "bne", "j", "b", "jr", "jal", "jalr"):
                        raise G.Stop(f"delay-slot@{ins.address:08X}")
                    if "$sp" in di.op_str and di.mnemonic not in \\
                            ("sq", "lq"):
                        # Addendum 91: sq/lq delay insns are spill
                        # traffic — the spill hooks decode them; other
                        # sp-relative delay insns (frame manipulation)
                        # still reject.
                        raise G.Stop(f"delay-slot@{ins.address:08X}")'''
assert old in txt, "guard anchor missing"
open(p, "w", encoding="utf-8").write(txt.replace(old, new, 1))
print("A91-APPLIED")

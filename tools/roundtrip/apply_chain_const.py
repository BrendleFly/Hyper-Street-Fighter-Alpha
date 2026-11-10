#!/usr/bin/env python3
"""Addendum CHAIN-CONST: the 0x7000 lui chain value stored in env as C text
"SP" leaks as an undeclared identifier whenever the chain VALUE (not a load
through it) is consumed — `move $s0,$2`, `addu $s0,$2,$a0`, `sw $s0,...`.
Fix: store the literal 0x70000000u; gcc materializes it with lui exactly
like the original's lui $2,0x7000. Chain-load macros are unaffected (they
are selected by kind=="chain", not by the expression text)."""
p = (r"C:\Users\user\Documents\ZCode\PS2_Decomp"
     r"\SFZFG Decomp Project\tools\roundtrip\gen_macro2.py")
txt = open(p, encoding="utf-8").read()

old = '''            if imm == 0x7000:
                env[dst] = ("val", "chain", "SP", None)'''
new = '''            if imm == 0x7000:
                # Addendum CHAIN-CONST: the expression text is the literal
                # (not an identifier) so consuming the chain VALUE in plain
                # C (`move $s0,$2` -> s0 = 0x70000000u) compiles — gcc
                # materializes it with lui exactly like the original.
                env[dst] = ("val", "chain", "0x70000000u", None)'''
assert txt.count(old) == 1, "anchor not unique"
txt = txt.replace(old, new, 1)
open(p, "w", encoding="utf-8").write(txt)
print("CHAIN-CONST-APPLIED")

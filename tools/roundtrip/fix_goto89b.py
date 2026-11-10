#!/usr/bin/env python3
"""Repair v2: the 89b block + lbl body both sit under the broken
header.  Rebuild the whole goto region: [89b handler] then [header]
then [lbl body + rest]."""
p = (r"C:\Users\user\Documents\ZCode\PS2_Decomp"
     r"\SFZFG Decomp Project\tools\roundtrip\gen_macro2.py")
lines = open(p, encoding="utf-8").read().split("\n")

hdr_i = None
for i, l in enumerate(lines):
    if "or tgt in loop_exits or direct_top)):" in l:
        hdr_i = i
        break
assert hdr_i is not None, "header not found"

# the 89b comment should be at hdr_i+1 (per the assertion message)
a89_i = hdr_i + 1
assert "Addendum 89b: BRANCH TO THE EXIT JR" in lines[a89_i], lines[a89_i]

# find the end of the 89b handler: its `continue` line
cont_i = None
for i in range(a89_i, a89_i + 40):
    if lines[i].strip() == "continue":
        cont_i = i
        break
assert cont_i is not None, "89b continue not found"

# lbl body resumes right after the 89b handler's dead lbl lines:
# find `lbl = CTX.endlbl.get(tgt)` after cont_i
lbl_i = None
for i in range(cont_i, cont_i + 12):
    if "lbl = CTX.endlbl.get(tgt)" in lines[i]:
        lbl_i = i
        break
assert lbl_i is not None, "lbl body not found after 89b"

block_89b = lines[a89_i:cont_i + 1]        # comment .. continue
header_lines = [lines[hdr_i]]              # the broken header alone
lbl_body = lines[lbl_i:]                   # lbl body + rest

# header loses nothing: its body (lbl...) is preserved in lbl_body
new = lines[:hdr_i] + block_89b + header_lines + lbl_body
open(p, "w", encoding="utf-8").write("\n".join(new))
print("REPAIRED-V2")

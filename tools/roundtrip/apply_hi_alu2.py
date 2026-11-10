#!/usr/bin/env python3
"""Addendum HI-ALU: hi-kind operands in reg-reg and/or/xor/subu reference
their pinned atom instead of the raw constant (which gcc would re-load with
an extra ori). Indentation-aware edit via block regex."""
import re
p = (r"C:\Users\user\Documents\ZCode\PS2_Decomp"
     r"\SFZFG Decomp Project\tools\roundtrip\gen_macro2.py")
txt = open(p, encoding="utf-8").read()

HI = ('{i}# Addendum HI-ALU: a lui\'d hi operand is already materialized\n'
      '{i}# in its own pinned register — reference the ATOM, matching the\n'
      '{i}# original\'s register-reuse encoding.\n'
      '{i}E1 = (f"SP_r{{e[3]}}" if e[1] == "hi" and e[3] in PIN else E)\n'
      '{i}E2 = (f"SP_r{{e2[3]}}" if e2[1] == "hi" and e2[3] in PIN\n'
      '{i}      else e2[2])\n')

count = 0
for op in ("subu", "and", "or", "xor"):
    pat = re.compile(
        r'(?P<pre>(?P<i>[ ]+)e2 = env\.get\(G\.rname\(t\[2\]\[1\]\)\)\n'
        r'(?P=i)if e2 is None:\n'
        r'(?P=i)    raise G\.Stop\("alu2-cold"\)\n'
        r')'
        r'(?P<post>(?:(?P=i)\#[^\n]*\n)?(?P=i)if dst in PIN:\n'
        r'(?P=i)    nm, df = alu_t_macro_def\("' + op + r'", dst, two=True\)\n'
        r'(?P=i)    ctx\.gp_def\(nm, df\)\n'
        r'(?P=i)    setreg\(dst, \("val", "u32",\n'
        r'(?:[ ]+)f"\{nm\}\(\{E\}, \{e2\[2\]\}\)", None\)\)\n'
        r')'
    )
    m = pat.search(txt)
    assert m, f"block not found for {op}"
    i = m.group("i")
    ins = HI.format(i=i)
    txt = txt[:m.end("pre")] + ins + txt[m.end("pre"):]
    seg_start = m.end("pre") + len(ins)
    seg_end = txt.find('raise G.Stop("alu:" + m)', seg_start)
    seg = txt[seg_start:seg_end]
    new_seg = seg.replace('f"{nm}({E}, {e2[2]})", None))',
                          'f"{nm}({E1}, {E2})", None))', 1)
    new_seg = re.sub(r'f"\(\{E\} ([&|^]|-) \(\{e2\[2\]\}\)\)"',
                     lambda mm: 'f"({E1} ' + mm.group(1) + ' ({E2}))"',
                     new_seg, count=1)
    txt = txt[:seg_start] + new_seg + txt[seg_end:]
    count += 1

open(p, "w", encoding="utf-8").write(txt)
print(f"HI-ALU-APPLIED to {count} ops")

#!/usr/bin/env python3
"""Addendum DS-DELAY (clean): consume a nop delay slot that lives at the start
of the next region slice (or was stripped by strip_leaf_frame) when a `jr ra`
(interior return) or branch ends its slice.

Census (all 11 delay-slot=33 functions x3 base configs):
  site A jr-ra tail:   0026B3A0 0026B4B0 0026B7F0 0026BBC0 00559E60 005745B0
  site C branch:       0022BD70 0022D180 0022E4E0 004D06E0 0056F400
In every case the delay slot at ins.address+4 is `0x00000000` (nop) and no
branch targets the delay-slot address.  The slice simply ends at the control
insn, so the delay insn is not in `body`; it may still be in the full stripped
body (next slice) or have been stripped by strip_leaf_frame (trailing-nop
strip removes it).

Fix: look the delay insn up in the full body.  If it is a real non-nop insn
we cannot place, still raise.  If it is a nop or absent, consume it as a
harmless nop and proceed as usual (emit `return;` for interior jr ra; normal
branch analysis for branches).  A non-nop delay slot at a slice end is not in
the current pool and still raises.
"""
p = (r"C:\Users\user\Documents\ZCode\PS2_Decomp"
     r"\SFZFG Decomp Project\tools\roundtrip\gen_macro2.py")
txt = open(p, encoding="utf-8").read()


def rep(before_anchor, after_anchor):
    global txt
    assert txt.count(before_anchor) == 1, "anchor not unique or missing"
    txt = txt.replace(before_anchor, after_anchor, 1)


# 1) expose the full insn address map inside structure_local so region()
#    (which walks sub-slices) can reach the delay slot at ins.address + 4.
rep('''    fn_end = [None]

    def region(body, va_lo, va_hi, env, nc, alias, crosses=None):''',
     '''    fn_end = [None]
    full_by_addr = {x.address: x for x in insns}

    def region(body, va_lo, va_hi, env, nc, alias, crosses=None):''')


# 2) Site A: interior jr ra at slice end.
rep('''                if i + 1 >= n:
                    raise G.Stop(f"delay-slot@{ins.address:08X}")
                di = body[i + 1]
                dact = []
                if di.mnemonic != "nop":''',
     '''                if i + 1 >= n:
                    di = full_by_addr.get(ins.address + 4)
                    if di is not None and di.mnemonic != "nop":
                        raise G.Stop(f"delay-slot@{ins.address:08X}")
                else:
                    di = body[i + 1]
                dact = []
                if di is not None and di.mnemonic != "nop":''')


# 3) Site C: branch at slice end.  `di` is hoisted above the
#    `if di.mnemonic != "nop":` check so the existing body (which follows
#    the anchor in the file) becomes the body of the new condition.
rep('''                dact = []
                if i + 1 >= n:
                    raise G.Stop(f"delay-slot@{ins.address:08X}")
                if body[i + 1].mnemonic != "nop":
                    di = body[i + 1]''',
     '''                dact = []
                if i + 1 >= n:
                    di = full_by_addr.get(ins.address + 4)
                    if di is not None and di.mnemonic != "nop":
                        raise G.Stop(f"delay-slot@{ins.address:08X}")
                else:
                    di = body[i + 1]
                if di is not None and di.mnemonic != "nop":''')

open(p, "w", encoding="utf-8").write(txt)
print("DS-DELAY-FIX-CLEAN-APPLIED")

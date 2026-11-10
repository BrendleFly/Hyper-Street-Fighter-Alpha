#!/usr/bin/env python3
"""Addendum UJ-DELAY: bare `b`/`j` (capstone renders `beq $zero,$zero` as
`b`) jumping into the frame-stripped epilogue zone.

Census (per-function first reject):
  func_004D8380: b 0x4D8C40  (fn_end=0x4D8C3C)
  func_00526960: b 0x526B40  (fn_end=0x526B3C)
  func_0052B980: b 0x52BCB4  (fn_end=0x52BCB0)

Each target is the exit `jr $ra` sitting just past the last body insn
(fn_end[0] = one past the last body insn).  The conditional-branch handler
already normalizes `va_hi < tgt <= va_hi + 0x40` targets to va_hi (Addendum
66/69); the bare-`b` handler lacked the equivalent, so these were rejected
as uncond-jump even though they have a nop delay slot and target the exit.

Fix: if the target lies in (fn_end[0], fn_end[0] + 0x40], normalize it to
fn_end[0] and let the existing goto machinery (label placed at the region
end by Addendum 69) take over.
"""
p = (r"C:\Users\user\Documents\ZCode\PS2_Decomp"
     r"\SFZFG Decomp Project\tools\roundtrip\gen_macro2.py")
txt = open(p, encoding="utf-8").read()


def rep(before_anchor, after_anchor):
    global txt
    assert txt.count(before_anchor) == 1, "anchor not unique or missing"
    txt = txt.replace(before_anchor, after_anchor, 1)


rep('''                t2 = G.branch_target(ins)
                # Addendum 71: BACKWARD bare goto = the loop back-edge
                # itself (`b top` ends every A44 loop).  `b` is not in
                # BRANCH_OPS, so the conditional path never sees it and
                # these died here (69-strong uncond-jump class).''',
     '''                t2 = G.branch_target(ins)
                # Addendum 66/69: a bare `b`/`j` (capstone renders
                # `beq $zero,$zero` as `b`) jumping into the frame-stripped
                # epilogue zone (the exit `jr $ra` sits just past the last
                # body insn) is normalized to the region end, mirroring the
                # conditional-branch A66 handling, so it becomes a goto to
                # the exit label.
                if t2 is not None and fn_end[0] is not None \
                        and fn_end[0] < t2 <= fn_end[0] + 0x40:
                    t2 = fn_end[0]
                # Addendum 71: BACKWARD bare goto = the loop back-edge
                # itself (`b top` ends every A44 loop).  `b` is not in
                # BRANCH_OPS, so the conditional path never sees it and
                # these died here (69-strong uncond-jump class).''')

open(p, "w", encoding="utf-8").write(txt)
print("UJ-DELAY-FIX-APPLIED")

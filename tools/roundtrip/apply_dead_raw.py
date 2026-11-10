#!/usr/bin/env python3
"""Addendum DEAD-RAW: after an interior `return;`, the original's remaining
insns are unreachable in C — gcc eliminates the whole block (volatile asm
inside unreachable blocks IS removed), losing the tail bytes (the
OP:addiu->ld class, 101 functions in the <=600B window alone).

Fix: once the walk passes an interior return, emit every remaining insn of
the region as a raw `.word` volatile-asm block.  Raw asm is byte-exact by
construction and cannot be deleted."""
p = (r"C:\Users\user\Documents\ZCode\PS2_Decomp"
     r"\SFZFG Decomp Project\tools\roundtrip\gen_macro2.py")
txt = open(p, encoding="utf-8").read()


def rep(old, new):
    global txt
    assert txt.count(old) == 1, "anchor not unique: " + old[:70]
    txt = txt.replace(old, new, 1)


# 1) dead flag + raw emission in the walk loop
rep('''                segs.append(("endlbl", CTX.endlbl[ins.address]))
                run_start = i''',
     '''                segs.append(("endlbl", CTX.endlbl[ins.address]))
                run_start = i
            if dead[0]:
                # Addendum DEAD-RAW: past an interior return the insns are
                # unreachable C — emit raw .word blocks (byte-exact, and
                # volatile+memory cannot be deleted or reordered).
                w = struct.unpack(
                    "<I", G.img[ins.address - 0x1F0000:
                                ins.address - 0x1F0000 + 4])[0]
                segs.append(("mraw", w))
                run_start = i + 1
                i += 1
                continue''')

# 2) set dead after the interior return is emitted
rep('''                segs.append(("acts", dact + [("mstmt", "return;")]))
                # the code after a return is another path — reset the
                # value env so stale pre-return definitions don't leak
                env = {}''',
     '''                segs.append(("acts", dact + [("mstmt", "return;")]))
                # Addendum DEAD-RAW: everything after this return is dead C
                # (gcc removes unreachable blocks wholesale) — raw-emit it.
                dead[0] = True
                # the code after a return is another path — reset the
                # value env so stale pre-return definitions don't leak
                env = {}''')

# 3) declare + reset the flag around both walks
rep('''    # set and re-walk for real.
    try:''',
     '''    # set and re-walk for real.
    dead = [False]
    try:''')
rep('''    CTX.endlbl_placed.clear()
    segs, _ = region(body, va, top_hi, {}, [0], alias)
    return segs, alias''',
     '''    CTX.endlbl_placed.clear()
    dead[0] = False
    segs, _ = region(body, va, top_hi, {}, [0], alias)
    return segs, alias''')

# 4) emitter: batch raw words into volatile-asm blocks
rep('''        def emit(segs_, indent):
        for seg in segs_:'''.replace("        def emit", "    def emit"),
     '''    def emit(segs_, indent):
        rawq = []
        def _flush_raw():
            if rawq:
                words = "\\\\n\\\\t".join(".word 0x%X" % w for w in rawq)
                stmts.append("    " * indent +
                             '__asm__ volatile("' + words + '" '
                             ': : : "memory");')
                del rawq[:]
        for seg in segs_:
            if seg[0] == "mraw":
                rawq.append(seg[1])
                continue
            _flush_raw()
            if seg[0] == "xgoto":''')

# 5) trailing flush after the for loop
rep('''                stmts.append("    " * indent + "}")

    emit(segs, 1)''',
     '''                stmts.append("    " * indent + "}")
        _flush_raw()

    emit(segs, 1)''')

open(p, "w", encoding="utf-8").write(txt)
print("DEAD-RAW-APPLIED")

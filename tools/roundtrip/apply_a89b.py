#!/usr/bin/env python3
"""Apply A88b (trailing-nop strip + re-index + body jr) and A89b
(exit-jr return branch) to the COMMITTED gen_macro2.py in one clean
pass.  Replaces the broken manual insertion."""
p = (r"C:\Users\user\Documents\ZCode\PS2_Decomp"
     r"\SFZFG Decomp Project\tools\roundtrip\gen_macro2.py")
txt = open(p, encoding="utf-8").read()

# ---- A88b part 1: trailing-nop strip before the jr checks ----
a1 = '''    K = -G.s16(imm(t0[2][1]))
    if insns[n - 1].mnemonic != "nop":
        return None
    if insns[n - 2].mnemonic != "jr" or "$ra" not in insns[n - 2].op_str:
        return None'''
n1 = '''    K = -G.s16(imm(t0[2][1]))
    # Addendum 88b: strip trailing nops FIRST — the shared-epilogue
    # shape (0021C7B0) carries TWO trailing nops after the jr, so the
    # old jr-at-n-2 check never matched it.
    while n > 0 and insns[n - 1].mnemonic == "nop":
        n -= 1
    if n < 4:
        return None
    if insns[n - 1].mnemonic != "jr" or "$ra" not in insns[n - 1].op_str:
        return None'''
assert a1 in txt, "A88b-1 anchor"
txt = txt.replace(a1, n1, 1)

# ---- A88b part 2: re-index te (n-3 -> n-2) ----
for a, b in [
    ("te = G.toks_of(insns[n - 3])", "te = G.toks_of(insns[n - 2])"),
    ('if insns[n - 3].mnemonic == "addiu"',
     'if insns[n - 2].mnemonic == "addiu"'),
    ('elif insns[n - 3].mnemonic in ("ld", "lq")',
     'elif insns[n - 2].mnemonic in ("ld", "lq")'),
    ('and "$ra" in insns[n - 3].op_str',
     'and "$ra" in insns[n - 2].op_str'),
    ('and "$sp" in insns[n - 3].op_str:',
     'and "$sp" in insns[n - 2].op_str:'),
    ('elif insns[n - 3].mnemonic not in ("ld", "lq", "addiu")',
     'elif insns[n - 2].mnemonic not in ("ld", "lq", "addiu")'),
    ('and "$sp" not in insns[n - 3].op_str:',
     'and "$sp" not in insns[n - 2].op_str:'),
    ("    m = n - 3                       # before the epilogue addiu",
     "    m = n - 2                       # before the epilogue addiu"),
]:
    assert a in txt, "A88b-2 anchor: " + a
    txt = txt.replace(a, b, 1)

# ---- A88b part 3: body keeps the jr at the stripped end ----
a3 = "    body = insns[pro:m] + [insns[n - 2]]"
n3 = "    body = insns[pro:m] + [insns[n - 1]]"
assert a3 in txt, "A88b-3 anchor"
txt = txt.replace(a3, n3, 1)

# ---- A89b: exit-jr return branch, BEFORE the goto special case ----
a4 = '''                    if (tgt is not None and ((tgt > va_hi
                            and fn_end[0] is not None and tgt <= fn_end[0])
                            or tgt in loop_exits or direct_top)):
                        lbl = CTX.endlbl.get(tgt)'''
n4 = '''                    # Addendum 89b: BRANCH TO THE EXIT JR — the jr
                    # lives beyond the body end (structure_local
                    # excludes it), so fn_end < tgt <= fn_end+0x10.  A
                    # conditional branch there is `if (taken) return;`
                    # in the DIRECT polarity.
                    if (tgt is not None and fn_end[0] is not None
                            and fn_end[0] < tgt <= fn_end[0] + 0x10):
                        if i > run_start:
                            acts, env = G.decode_run(
                                body[run_start:i], env, nc)
                            segs.append(("acts", acts))
                        producer = body[i - 1] if i > 0 else None
                        cond = G.extract_cond(producer, ins, env, None)
                        if cond[0] == "mtest":
                            dmap = {"beqz": "bool0", "bnez": "bool1",
                                    "bgez": "ge0", "bltz": "lt0",
                                    "blez": "le0", "bgtz": "gt0"}
                            cond = ("mtest", cond[1],
                                    dmap.get(ins.mnemonic, cond[2]))
                        else:
                            _, E1, E2, k2, cr = cond
                            cond = ("mtest2", E1, E2, k2, cr)
                        segs.append(("if", cond,
                                     [("acts",
                                       [("mstmt", "return;")])], None))
                        run_start = i + 2
                        i += 2
                        continue
                    if (tgt is not None and ((tgt > va_hi
                            and fn_end[0] is not None and tgt <= fn_end[0])
                            or tgt in loop_exits or direct_top)):
                        lbl = CTX.endlbl.get(tgt)'''
assert a4 in txt, "A89b anchor"
txt = txt.replace(a4, n4, 1)

open(p, "w", encoding="utf-8").write(txt)
print("A88b+A89b APPLIED CLEANLY")

#!/usr/bin/env python3
"""Addendum 92: interior-return delay insns — decode before return;.
A78 required a nop delay after interior jr ra; real delay insns (33-
class residue) execute before the return completes, so decode them
first (guarded), then emit return;.  DSDBG2 probe kept for rejects."""
p = (r"C:\Users\user\Documents\ZCode\PS2_Decomp"
     r"\SFZFG Decomp Project\tools\roundtrip\gen_macro2.py")
txt = open(p, encoding="utf-8").read()

old = '''            if ins.mnemonic == "jr" and "$ra" in ins.op_str:
                # Addendum 78: INTERIOR RETURN — a jr ra before the
                # function's final one is a C 'return;' (the no-return
                # model).  gcc -O1 regenerates its own restore/jr here
                # and cross-jumps shared epilogues on its own.  The
                # delay slot must be a nop.
                if i + 1 >= n or body[i + 1].mnemonic != "nop":
                    raise G.Stop(f"delay-slot@{ins.address:08X}")
                if i > run_start:
                    acts, env = G.decode_run(body[run_start:i], env, nc)
                    segs.append(("acts", acts))
                segs.append(("acts", [("mstmt", "return;")]))'''
new = '''            if ins.mnemonic == "jr" and "$ra" in ins.op_str:
                # Addendum 78/92: INTERIOR RETURN — a jr ra before the
                # function's final one is a C 'return;' (the no-return
                # model).  gcc -O1 regenerates its own restore/jr here
                # and cross-jumps shared epilogues on its own.
                # Addendum 92: a REAL delay insn executes before the
                # return completes — decode it first (spill hooks
                # handle sp-relative sq/lq/lw/sw; branches/sp-writes/
                # ra-writes still reject with DSDBG2 evidence).
                if i + 1 >= n:
                    raise G.Stop(f"delay-slot@{ins.address:08X}")
                di = body[i + 1]
                dact = []
                if di.mnemonic != "nop":
                    dt0 = G.toks_of(di)
                    ddst = G.rname(dt0[0][1]) if dt0 and dt0[0][0] == "r" \\
                        else None
                    bad = (di.mnemonic in G.BRANCH_OPS
                           or di.mnemonic in ("beq", "bne", "j", "b",
                                              "jr", "jal", "jalr")
                           or ("$sp" in di.op_str
                               and di.mnemonic not in ("sq", "lq"))
                           or ddst == 31)
                    if bad:
                        if os.environ.get("DSDBG2"):
                            print("DSDBG2 %08X iret-delay %s %s" % (
                                va, di.mnemonic, di.op_str), flush=True)
                        raise G.Stop(
                            f"delay-slot@{ins.address:08X}")
                    dact, env = G.decode_run([di], env, nc)
                if i > run_start:
                    acts, env = G.decode_run(body[run_start:i], env, nc)
                    segs.append(("acts", acts))
                segs.append(("acts", dact + [("mstmt", "return;")]))'''
assert old in txt, "interior-return anchor missing"
open(p, "w", encoding="utf-8").write(txt.replace(old, new, 1))
print("A92-APPLIED")

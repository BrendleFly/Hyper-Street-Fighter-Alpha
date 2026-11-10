#!/usr/bin/env python3
"""Insert the DSDBG probe into the A90 delay-slot guard (v3)."""
p = (r"C:\Users\user\Documents\ZCode\PS2_Decomp"
     r"\SFZFG Decomp Project\tools\roundtrip\gen_macro2.py")
txt = open(p, encoding="utf-8").read()

anchor = 'dact, env = G.decode_run([di], env, nc)'
i = txt.index(anchor)
ls = txt.rfind("\n", 0, i) + 1
indent = txt[ls:i]

L = []
A = L.append
A('                    if os.environ.get("DSDBG") and (')
A('                            "$sp" in di.op_str or di.mnemonic in')
A('                            ("sq", "lq", "jr", "j", "b", "beq",')
A('                             "bne")):')
A('                        print("DSDBG %08X delay@%08X %s %s '
  '(branch %s@%08X)" % (va, di.address, di.mnemonic, di.op_str,')
A('                              ins.mnemonic, ins.address), '
  'flush=True)')
A('                        raise G.Stop(')
A('                            "delay-shape@%08X" % ins.address)')
probe = "\n".join(L) + "\n"

if "DSDBG" in txt:
    print("ALREADY-PRESENT")
else:
    txt = txt[:ls] + probe + indent + txt[ls:]
    open(p, "w", encoding="utf-8").write(txt)
    print("DSDBG-INSERTED")

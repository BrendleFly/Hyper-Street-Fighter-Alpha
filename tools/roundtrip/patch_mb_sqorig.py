#!/usr/bin/env python3
"""Port the #SQORIG frame rewrite into match_build.py (route parity,
Addendum 63/64).  Run ON build-box: python3 patch_mb_sqorig.py"""
import re

P = "/home/user/sfzfg/roundtrip/src_ro9/match_build.py"
txt = open(P).read()
if "_rewrite_frame_run" in txt:
    print("ALREADY-PATCHED")
    raise SystemExit

block = '''
_REGNUM = {"at": 1, "v0": 2, "v1": 3, "a0": 4, "a1": 5, "a2": 6, "a3": 7,
           "t0": 8, "t1": 9, "t2": 10, "t3": 11, "t4": 12, "t5": 13,
           "t6": 14, "t7": 15, "s0": 16, "s1": 17, "s2": 18, "s3": 19,
           "s4": 20, "s5": 21, "s6": 22, "s7": 23, "t8": 24, "t9": 25,
           "gp": 28, "sp": 29, "fp": 30, "ra": 31}


def _regnum(tok):
    tok = tok.lstrip("$")
    if tok.isdigit():
        return int(tok)
    return _REGNUM.get(tok)


def _rewrite_frame_run(seg, amap):
    # Addendum 63 route parity: re-anchor the save/restore run to the
    # ORIGINAL frame layout (same rewrite as install_wins2.postprocess_s).
    out = []
    for ln in seg.split("\\n"):
        s = ln.replace("\\t", " ").strip()
        m = re.match(r"^(addiu|subu|addu)\\s+(\\$\\w+),\\s*(\\$\\w+),\\s*(-?\\w+)$",
                     s)
        if m and _regnum(m.group(2)) == 29 and _regnum(m.group(3)) == 29 \\
                and 29 in amap:
            out.append("\\taddiu\\t$sp,$sp,%d" % amap[29])
            continue
        m2 = re.match(r"^(sd|sq|ld|lq)\\s+\\$(\\w+),\\s*"
                      r"(-?[\\da-fA-Fx]+)\\(\\$(\\w+)\\)$", s)
        if m2 and _regnum(m2.group(4)) == 29 \\
                and _regnum(m2.group(2)) in amap:
            out.append("\\t%s\\t$%s,%d($sp)"
                       % (m2.group(1), m2.group(2),
                          amap[_regnum(m2.group(2))]))
            continue
        out.append(ln)
    return "\\n".join(out)

'''

anchor = "def postprocess_s(path):\n    txt = open(path).read()\n"
assert anchor in txt, "anchor missing"
txt = txt.replace(anchor, block + "\n" + anchor, 1)

# insert the SQORIG rewrite right before the noreorder pass inside
# postprocess_s (robust anchor: first "    lines = txt.split" after the
# postprocess_s definition, which follows the SPRA block)
ppi = txt.index("def postprocess_s")
li = txt.index("    lines = txt.split(", ppi)
inject = '''    m_sq = re.search(r"#SQORIG K=(-?\\d+);P=([^;\\"\\\\\\n]*);E=([^;\\"\\\\\\n]*)", txt)
    if m_sq:
        def parse_run(run):
            amap = {}
            for ent in run.split(","):
                if ":" not in ent:
                    continue
                r, _, o = ent.partition(":")
                amap[int(r)] = int(o, 0)
            return amap
        pmap = parse_run(m_sq.group(2))
        emap = parse_run(m_sq.group(3))
        first_app = txt.find("#APP")
        last_noapp = txt.rfind("#NO_APP")
        if first_app != -1 and last_noapp != -1:
            head = txt[:first_app]
            body = txt[first_app:last_noapp + len("#NO_APP")]
            tail = txt[last_noapp + len("#NO_APP"):]
            txt = _rewrite_frame_run(head, pmap) + body \\\\
                + _rewrite_frame_run(tail, emap)
'''
txt = txt[:li] + inject + txt[li:]
open(P, "w").write(txt)
print("PATCHED")

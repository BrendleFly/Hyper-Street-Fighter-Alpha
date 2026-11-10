#!/usr/bin/env python3
"""Fix the double-backslash line continuation inserted by patch_mb_sqorig.
Run ON build-box."""
p = "/home/user/sfzfg/roundtrip/src_ro9/match_build.py"
t = open(p).read()
bad = "txt = _rewrite_frame_run(head, pmap) + body \\\n"
good = "txt = _rewrite_frame_run(head, pmap) + body \\\n"
# 'bad' above is TWO chars backslash-backslash + newline in source == a
# single backslash in the file text?  No: python string '\\' is ONE
# backslash char.  The FILE contains two backslash chars before \n.
two = chr(92) * 2
one = chr(92)
bad_line = "txt = _rewrite_frame_run(head, pmap) + body " + two + "\n"
good_line = "txt = _rewrite_frame_run(head, pmap) + body " + one + "\n"
assert bad_line in t, "pattern missing"
t = t.replace(bad_line, good_line)
open(p, "w").write(t)
print("FIXED")

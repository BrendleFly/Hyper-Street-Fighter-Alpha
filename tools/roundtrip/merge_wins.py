#!/usr/bin/env python3
"""Merge a foreign node's wins (matched.txt + .c files) into this repo.

Usage: merge_wins.py <foreign_src_ro9_dir> [mine_src_ro9_dir]

Defaults to the local repo's src/ro9 relative to this script.

Both nodes solo-verify every win (install_wins2) and the master gate
(match_build) re-verifies the union in-image, so the merge is a plain
set-union on stems: take foreign entries whose stems we don't have yet,
copy their .c files in, and append the entries to matched.txt.  Stems we
already have are left untouched (our lane choice stands).
"""
import os
import shutil
import sys

FOREIGN = sys.argv[1]
if len(sys.argv) > 2:
    MINE = sys.argv[2]
else:
    MINE = os.path.join(os.path.dirname(os.path.abspath(__file__)),
                        "..", "..", "src", "ro9")
    MINE = os.path.normpath(MINE)

mine_lines = [l.rstrip("\n") for l in open(f"{MINE}/matched.txt") if l.strip()]
mine_stems = {l.split(":")[0].split("@")[0] for l in mine_lines}

foreign_lines = [l.rstrip("\n") for l in
                 open(f"{FOREIGN}/matched.txt") if l.strip()]
added, copied = [], 0
for l in foreign_lines:
    stem = l.split(":")[0].split("@")[0]
    if stem in mine_stems:
        continue
    src_c = f"{FOREIGN}/{stem}.c"
    if not os.path.exists(src_c):
        print(f"  SKIP {stem}: no .c on foreign node")
        continue
    shutil.copy2(src_c, f"{MINE}/{stem}.c")
    copied += 1
    mine_lines.append(l)
    mine_stems.add(stem)
    added.append(stem)

with open(f"{MINE}/matched.txt", "w", newline="\n") as f:
    f.write("\n".join(mine_lines) + "\n")

print(f"merged {len(added)} wins ({copied} .c copied); "
      f"matched.txt now {len(mine_lines)}")
if added:
    print("new:", " ".join(added))

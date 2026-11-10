#!/usr/bin/env python3
"""Build the matched-idiom corpus: for every MATCHED function, emit a
disassembly text (capstone over the .s .word encodings) paired with its
C solution.  Output: JSONL {stem, asm_text, c_path, size} for the
embedding index.

  python idiom_corpus.py [--limit N]
"""
import glob
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import frame_census_v2 as F          # noqa: E402  (load_insns_full + F.ASM)

OUT = os.path.join(HERE, "idiom_corpus.jsonl")


def disasm_text(insns):
    lines = []
    for x in insns:
        op = x.op_str.replace(" ", "")
        lines.append(f"{x.mnemonic} {op}")
    return "\n".join(lines)


def main():
    limit = int(sys.argv[sys.argv.index("--limit") + 1]) \
        if "--limit" in sys.argv else 0
    matched = set(l.strip().split(":")[0].split("@")[0]
                  for l in open(F.MATCHED) if l.strip())
    n = 0
    with open(OUT, "w", encoding="utf-8") as out:
        for s in sorted(glob.glob(os.path.join(F.ASM, "func_*.s"))):
            stem = os.path.basename(s)[:-2]
            if stem not in matched:
                continue
            cpath = os.path.join(os.path.dirname(os.path.dirname(F.ASM)),
                                 "src", "ro9", stem + ".c")
            if not os.path.exists(cpath):
                continue
            va, size, insns = F.load_insns_full(s)
            if va is None or size == 0 or not insns:
                continue
            rec = {
                "stem": stem,
                "asm_text": disasm_text(insns),
                "c_path": cpath,
                "size": size,
            }
            out.write(json.dumps(rec) + "\n")
            n += 1
            if limit and n >= limit:
                break
    print(f"corpus: {n} matched functions -> {OUT}")


if __name__ == "__main__":
    main()

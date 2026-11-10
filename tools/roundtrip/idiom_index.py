#!/usr/bin/env python3
"""Matched-idiom index: embed the corpus assembly texts and support
nearest-neighbor search from an UNMATCHED function's disassembly to the
most similar MATCHED functions (with their C solutions).

  python idiom_index.py build              # embed corpus (resumable)
  python idiom_index.py search func_XXXXXXX [-k 5]
"""
import json
import os
import sqlite3
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "semantic"))
CORPUS = os.path.join(HERE, "idiom_corpus.jsonl")
INDEX_DIR = os.path.join(HERE, "index", "idiom-qwen3")
DB = os.path.join(INDEX_DIR, "meta.sqlite3")


def embedder():
    sys.path.insert(0, os.path.join(HERE, "..", "semantic"))
    import ro9_sem
    return ro9_sem.VendoredEmbedder()


def build():
    os.makedirs(INDEX_DIR, exist_ok=True)
    con = sqlite3.connect(DB)
    con.execute("CREATE TABLE IF NOT EXISTS vecs "
                "(stem TEXT PRIMARY KEY, v BLOB, c_path TEXT, size INT)")
    con.commit()
    emb = embedder()
    recs = [json.loads(l) for l in open(CORPUS, encoding="utf-8")]
    have = {r[0] for r in con.execute("SELECT stem FROM vecs")}
    todo = [r for r in recs if r["stem"] not in have]
    print(f"{len(todo)} to embed ({len(have)} already indexed)")
    for i, r in enumerate(todo):
        v = emb.embed_all([r["asm_text"]])[0].astype(np.float32).tobytes()
        con.execute("INSERT OR REPLACE INTO vecs VALUES (?,?,?,?)",
                    (r["stem"], v, r["c_path"], r["size"]))
        if (i + 1) % 50 == 0:
            con.commit()
            print(f"  {i + 1}/{len(todo)}", flush=True)
    con.commit()
    print("index complete")


def search(stem, k=5):
    sys.path.insert(0, HERE)
    import frame_census_v2 as F
    va, size, insns = F.load_insns_full(
        os.path.join(F.ASM, stem + ".s"))
    from idiom_corpus import disasm_text
    q = embedder().embed_all([disasm_text(insns)])[0].astype(np.float32)
    con = sqlite3.connect(DB)
    best = []
    for st, v, cpath, sz in con.execute(
            "SELECT stem, v, c_path, size FROM vecs"):
        d = float(np.dot(q, np.frombuffer(v, dtype=np.float32)))
        best.append((d, st, cpath, sz))
    best.sort(reverse=True)
    for d, st, cpath, sz in best[:k]:
        print(f"{d:.4f}  {st}  ({sz}B)  {cpath}")


if __name__ == "__main__":
    if sys.argv[1] == "build":
        build()
    elif sys.argv[1] == "search":
        k = 5
        if "-k" in sys.argv:
            k = int(sys.argv[sys.argv.index("-k") + 1])
        stem = sys.argv[2]
        search(stem, k)

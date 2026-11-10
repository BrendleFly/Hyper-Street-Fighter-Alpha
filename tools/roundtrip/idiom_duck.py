#!/usr/bin/env python3
"""DuckDB over the matched-idiom corpus: (function, mnemonic n-gram)
table + queries that mine proven C idioms for the stuck pools.

  python idiom_duck.py build            # (re)build the ngram table
  python idiom_duck.py q "<sql>"        # run a query
"""
import glob
import json
import os
import sys

import duckdb

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import frame_census_v2 as F          # noqa: E402

DB = os.path.join(HERE, "idiom_ngrams.duckdb")
CORPUS = os.path.join(HERE, "idiom_corpus.jsonl")


def build():
    # bulk path: write a CSV of (stem, seq) then INSERT SELECT — DuckDB's
    # bulk loader is orders of magnitude faster than executemany.
    import csv
    csvp = os.path.join(HERE, "idiom_pairs.csv")
    n = 0
    with open(csvp, "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f)
        for line in open(CORPUS, encoding="utf-8"):
            r = json.loads(line)
            seq = [l.split(" ", 1)[0] for l in r["asm_text"].split("\n")]
            for i in range(len(seq) - 5):
                w.writerow((r["stem"], " ".join(seq[i:i + 6])))
                n += 1
    con = duckdb.connect(DB)
    con.execute("CREATE OR REPLACE TABLE pairs (stem VARCHAR, seq VARCHAR)")
    con.execute("INSERT INTO pairs SELECT * FROM read_csv(?, header=false, columns={'stem':'VARCHAR','seq':'VARCHAR'})",
                [csvp])
    os.remove(csvp)
    print(f"pairs: {con.execute('SELECT COUNT(*) FROM pairs').fetchone()[0]}")
    print(f"stems: {con.execute('SELECT COUNT(DISTINCT stem) FROM pairs').fetchone()[0]}")


def q(sql):
    con = duckdb.connect(DB, read_only=True)
    for row in con.execute(sql).fetchall():
        print(" | ".join(str(x) for x in row))


if __name__ == "__main__":
    if sys.argv[1] == "build":
        build()
    elif sys.argv[1] == "q":
        q(sys.argv[2])

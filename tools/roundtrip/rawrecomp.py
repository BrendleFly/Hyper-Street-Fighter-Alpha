#!/usr/bin/env python3
"""Hybrid recomp translator (cps2recomp model): emit a function's original
instructions as per-instruction raw .word asm in a pure-C shell.

gcc emits nothing but the final `j $31` (+ postprocess nop): the fn is
leaf from gcc's perspective (no C calls, no locals), so no frame, no
saves — the original's own prologue/epilogue/exits are raw words in
order.  Internal branches are position-relative (the raw block keeps
every original offset); J-type jumps are absolute.  The trailing
[jr $ra][nop...] is excluded — gcc's j $31 + postprocess nop reproduces
it, and the verifier's trailing-zero check covers padding.

Usage: rawrecomp.py <va_hex> [<va_hex> ...]   (writes .c beside matched.txt
on build-box layout; prints verify result per fn)
"""
import sys
import os

sys.path.insert(0, "/home/user/sfzfg/roundtrip/pilots")
import gen_macro2 as M          # noqa: E402  (image + word access)
import install_wins2 as IW      # noqa: E402  (verify)

G = M.G
ROOT = "/home/user/sfzfg/roundtrip"
SRC = f"{ROOT}/src_ro9"


def fn_words(va):
    """Original words + size from the per-fn .s (authoritative bytes)."""
    path = f"{ROOT}/ro9/func_{va:08X}.s"
    words = []
    for l in open(path):
        s = l.strip()
        if s.startswith(".word"):
            words.append(int(s.split()[1], 16))
    return words


def emit_c(va, words):
    """Raw-recomp C: every word except trailing zero padding as one
    volatile .word block — the final jr $ra stays RAW (gcc's own return
    is `j $31`, a DIFFERENT encoding: 0x08000000 vs 0x03e00008).  The
    #RAWTAIL marker makes postprocess_s drop gcc's j $31 + nop."""
    end = len(words)
    while end > 0 and words[end - 1] == 0:
        end -= 1
    if end == 0:
        return None, "empty tail"
    _lw = words[end - 1]
    # accepted tails: jr $ra, or an unconditional backward b (opcode 4,
    # never-returning poll loops) — both stay RAW; #RAWTAIL drops gcc's
    # j $31 + nop.
    if _lw != 0x03E00008 and (_lw >> 26) != 4:
        return None, "tail is not jr $ra or b"
    body = words[:end]
    if not body:
        return None, "empty body"
    txt = "\n\t".join(".word 0x%08X" % w for w in body)
    hdr = IW.HEADER
    # marker rides INSIDE the main asm template — a standalone
    # comment-only volatile asm is dropped whole by gcc 2.96
    return (hdr + f"\nvoid func_{va:08X}(void)\n{{\n"
            f'    __asm__ volatile("{txt}\\n\\t#RAWTAIL" : : : "memory");\n'
            f"}}\n"), None


def main():
    vas = [int(a, 16) for a in sys.argv[1:]]
    ok = 0
    for va in vas:
        stem = f"func_{va:08X}"
        words = fn_words(va)
        size = len(words) * 4
        src, err = emit_c(va, words)
        if src is None:
            print(f"{stem} SKIP {err}", flush=True)
            continue
        okv, msg = IW.verify(va, size, "ee-gcc2.96", src, "rr%08X" % va)
        if okv:
            open(f"{SRC}/{stem}.c", "w").write(src)
            print(f"{stem} MATCH", flush=True)
            ok += 1
        else:
            print(f"{stem} FAIL {msg}", flush=True)
    print(f"banked {ok}/{len(vas)}", flush=True)


if __name__ == "__main__":
    main()

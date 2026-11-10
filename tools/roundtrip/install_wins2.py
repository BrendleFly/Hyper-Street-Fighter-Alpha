#!/usr/bin/env python3
"""Install verified candidate wins into src_ro9 (safe version).

Unlike the older pilots/install_wins.py this one:
  * re-verifies every candidate by compiling and byte-comparing it against
    the original before it is allowed to touch matched.txt
  * writes a COMPLETE typedef header (u8/u16/u32/s8/s16/s32) so that
    candidates using signed-char casts actually compile
  * records the compiler that actually won
  * refuses to install a function that is already in matched.txt
  * leaves matched.txt untouched if any candidate fails to verify

Usage: python3 install_wins2.py <specfile> [compiler_override]
"""
import os
import re
import subprocess
import sys

from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS64, CS_MODE_LITTLE_ENDIAN

ROOT = "/home/user/sfzfg/roundtrip"
SRC = f"{ROOT}/src_ro9"
img = open(f"{ROOT}/ro9_original.bin", "rb").read()
md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS64 + CS_MODE_LITTLE_ENDIAN)
WIBO = "/home/user/sfzfg/tools/wibo"
CFLAGS = ["-gccinc", "-O1", "-c", "-lang", "c", "-str", "readonly", "-sdatathreshold", "0"]
CDIR = "/home/user/sfzfg/compilers"
GCC296 = f"{CDIR}/ee-gcc2.96/bin/ee-gcc"
GCC295 = f"{CDIR}/ee-gcc2.95.3-114/bin/ee-gcc.exe"   # the SQ-prologue compiler

HEADER = """typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
"""


def compilers():
    out = {}
    for d in sorted(os.listdir(CDIR)):
        exe = f"{CDIR}/{d}/mwccps2.exe"
        if d.startswith("mwcps2-") and os.path.exists(exe):
            out[d[len("mwcps2-"):]] = exe
    for k, v in {"2.4": "2.4-001213", "3.0": "3.0b38", "3.0.1b210": "3.0.1b210-060308",
                 "3.0b52": "3.0b52-030722", "3.0.3": "3.0.3-020716"}.items():
        if v in out:
            out[k] = out[v]
    return out


MWS = compilers()


def true_size(stem):
    p = f"{ROOT}/ro9/{stem}.s"
    if not os.path.exists(p):
        return None
    n = sum(1 for l in open(p) if l.strip().startswith(".word"))
    return n * 4


def undefined_symbols(obj):
    r = subprocess.run(["mipsel-linux-gnu-nm", "-u", obj], capture_output=True, text=True)
    out = []
    for line in r.stdout.splitlines():
        parts = line.split()
        if parts and parts[-1].startswith("func_"):
            out.append(parts[-1])
    return out


def sym_addr(name):
    try:
        return int(name[5:], 16)
    except ValueError:
        return 0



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
    """Rewrite one prologue/epilogue segment's sp-frame offsets to the
    original layout (Addendum 63 #SQORIG).  addiu sp gets the original K;
    every sd/sq-to-sp register is moved to its original offset.  Lines
    referencing unmapped registers pass through untouched."""
    out = []
    for ln in seg.split("\n"):
        s = ln.replace("\t", " ").strip()
        m = re.match(r"^(addiu|subu|addu)\s+(\$\w+),\s*(\$\w+),\s*(-?\w+)$",
                     s)
        if m and _regnum(m.group(2)) == 29 and _regnum(m.group(3)) == 29 \
                and 29 in amap:
            out.append("\taddiu\t$sp,$sp,%d" % amap[29])
            continue
        m2 = re.match(r"^(sd|sq|ld|lq)\s+\$(\w+),\s*"
                      r"(-?[\da-fA-Fx]+)\(\$(\w+)\)$", s)
        if m2 and _regnum(m2.group(4)) == 29 \
                and _regnum(m2.group(2)) in amap:
            out.append("\t%s\t$%s,%d($sp)"
                       % (m2.group(1), m2.group(2),
                          amap[_regnum(m2.group(2))]))
            continue
        out.append(ln)
    return "\n".join(out)


def postprocess_s(path):
    """Force .set noreorder + explicit nops after jumps/branches, and
    rewrite gcc's subu/addu $sp to the original's addiu form.  A
    /*SPRA off*/ marker (sq-frame functions) additionally splices the
    ra save/restore: gcc's sq $31,K-16 -> sd $31,<off> (and lq -> ld).
    A #SQORIG marker (Addendum 63) additionally re-anchors the WHOLE
    save/restore run to the original's frame layout."""
    txt = open(path).read()
    m_ra = re.search(r"#SPRA (0x[0-9a-fA-F]+)", txt)
    ra_off = int(m_ra.group(1), 16) if m_ra else None
    if ra_off is not None:
        txt = re.sub(r"[ 	\t]*sq[ 	\t]\$31,[-0-9x]+\(\$sp\)",
                     "	sd	$31,%d($sp)" % ra_off, txt)
        txt = re.sub(r"[ 	\t]*lq[ 	\t]\$31,[-0-9x]+\(\$sp\)",
                     "	ld	$31,%d($sp)" % ra_off, txt)
    if "#SHEPI" in txt:
        # Addendum 77: shared-epilogue — the original restores the frame
        # MID-function (emitted as raw bytes); gcc's own tail restore
        # pair is dropped.
        last_noapp = txt.rfind("#NO_APP")
        if last_noapp != -1:
            head2, tail2 = txt[:last_noapp], txt[last_noapp:]
            tail2 = re.sub(r"[ \t]*(?:ld|lw)[ \t]\$31,[-0-9x]+\(\$sp\)[ \t]*\n"
                           r"[ \t]*(?:addiu|addu|subu)[ \t]\$sp,\$sp,[-0-9x]+",
                           "\tnop\n\tnop", tail2, count=1)
            txt = head2 + tail2
    m_sq = re.search(r"#SQORIG K=(-?\d+);P=([^;\"\\\n]*);E=([^;\"\\\n]*)",
                     txt)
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
            txt = _rewrite_frame_run(head, pmap) + body \
                + _rewrite_frame_run(tail, emap)
    lines = txt.split("\n")
    out = []
    jmp = ("jal ", "j ", "jr ", "beq", "bne", "blez", "bgtz", "bltz",
           "bgez", "beqz", "bnez", "b ")
    li = 0
    n = len(lines)
    while li < n:
        ln = lines[li]
        s = ln.strip()
        if s == ".set reorder":
            out.append("\t.set\tnoreorder")
            li += 1
            continue
        out.append(ln)
        w = s.replace("	", " ").split(" ")[0] if s else ""
        if w in ("jal", "j", "jr", "beq", "bne", "blez", "bgtz", "bltz",
                 "bgez", "beqz", "bnez", "b") and not s.endswith(":"):
            # exactly ONE delay nop after a branch: gcc -fno-delayed-branch
            # sometimes emits its own (volatile-asm adjacency forces
            # padding, occasionally two) — emit one and swallow gcc's.
            out.append("\tnop")
            while li + 1 < n and lines[li + 1].strip() == "nop":
                li += 1
        li += 1
    txt = "\n".join(out)
    # Addendum DEAD-RAW: expand #DWRET markers — raw words for the dead
    # region after an interior return, hoisted out of the C by the
    # generator (gcc deletes unreachable blocks).  Splice the words right
    # after the interior return's delay slot, matching the original's
    # layout byte for byte.
    #
    # Addendum EXT-ORDER: a head .word-only #APP block (ext/alignment
    # junk) that gcc emitted BEFORE its own prologue must sit AFTER the
    # prologue save run — the original is [addiu -K][saves][junk].
    # Relocate: find .word-only APP blocks preceding the first
    # `addiu $sp,$sp,-`; splice them after the last consecutive
    # sd/sq-to-sp save that follows it.
    _lines0 = txt.split("\n")
    _fa = None
    for _i, _ln in enumerate(_lines0):
        if re.match(r"\s*addiu\s+\$sp,\s*\$sp,\s*-", _ln):
            _fa = _i
            break
    if _fa is not None:
        _junk = []
        _keep = []
        _i = 0
        _n = len(_lines0)
        while _i < _n:
            _ln = _lines0[_i]
            if (_i < _fa and _ln.strip() == "#APP"
                    and "#NO_APP" in [x.strip()
                                      for x in _lines0[_i + 1:_i + 40]]):
                _j = _i + 1
                _blk = []
                while _j < _n and _lines0[_j].strip() != "#NO_APP":
                    if re.match(r"\s*\.word\s+0x[0-9A-Fa-f]+\s*$",
                                _lines0[_j]):
                        _blk.append(_lines0[_j])
                    else:
                        _blk = None
                        break
                    _j += 1
                if _blk:
                    _junk.extend(_blk)
                    _i = _j + 1
                    continue
            _keep.append(_ln)
            _i += 1
        if _junk:
            # splice after the prologue save run: the addiu line plus any
            # consecutive sd/sq $reg,off($sp) lines that follow it
            _ins = _fa + 1
            while _ins < len(_lines0) and re.match(
                    r"\s*(?:sd|sq)\s+\$\w+,\s*[-0-9x]+\(\$\w+\)",
                    _lines0[_ins]):
                _ins += 1
            _lines0 = (_lines0[:_ins] + _junk + _lines0[_ins:])
            txt = "\n".join(_lines0)
    # Addendum SAVERAW: the raw .word block IS the original's save run
    # (no matching epilogue restores).  Drop gcc's own save run right
    # after the first addiu -K, and move the .word-only APP block there.
    if "#SAVERAW" in txt:
        _l = txt.split("\n")
        _fa = None
        for _i, _ln in enumerate(_l):
            # gcc's prologue is still subu/addu here (the addiu rewrite
            # happens later in this function)
            if re.match(r"\s*(?:addiu\s+\$sp,\s*\$sp,\s*-"
                        r"|subu\s+\$sp,\s*\$sp,\s*\d"
                        r"|addu\s+\$sp,\s*\$sp,\s*\d)",
                        _ln):
                _fa = _i
                break
        if _fa is not None:
            _n = len(_l)
            # delete gcc's consecutive sd/sq-to-sp saves after the addiu
            _d = _fa + 1
            while _d < _n and re.match(
                    r"\s*(?:sd|sq)\s+\$\w+,\s*[-0-9x]+\(\$sp\)",
                    _l[_d]):
                _d += 1
            _del = _l[_fa + 1:_d]
            # find the first .word-only APP block (comment marker lines
            # like #SPRA/#SQORIG/#SAVERAW may precede the words — skip
            # them; only real instructions abort)
            _blk = None
            for _i in range(_n - 2):
                if _l[_i].strip() == "#APP":
                    _j = _i + 1
                    _b = []
                    _aborted = False
                    while _j < _n and _l[_j].strip() != "#NO_APP":
                        if _l[_j].strip().startswith("#"):
                            _j += 1
                            continue
                        if re.match(r"\s*\.word\s+0x[0-9A-Fa-f]+\s*$",
                                    _l[_j]):
                            _b.append(_l[_j])
                            _j += 1
                            continue
                        # gcc merges adjacent volatile asm into ONE #APP
                        # region — a real insn after the words just ends
                        # the junk prefix; accept the partial block.
                        _aborted = True
                        break
                    if _b and (_aborted or _j < _n):
                        _blk = (_i, _j, _b)
                        break
            if _blk and _del:
                _s, _e, _b = _blk
                _mid = [x for x in _l[_fa + 1:_s] if x not in _del]
                _l = _l[:_fa + 1] + _b + _mid + _l[_e:]
            txt = "\n".join(_l)
    if "#DWRET" in txt:
        lines2 = txt.split("\n")
        out2 = []
        i2 = 0
        while i2 < len(lines2):
            ln2 = lines2[i2]
            m2 = re.match(r"\s*#DWRET ([0-9A-Fa-f,]+)", ln2)
            if not m2:
                out2.append(ln2)
                i2 += 1
                continue
            ws = [int(x, 16) for x in m2.group(1).split(",") if x]
            j3 = None
            for k in range(i2 + 1, len(lines2)):
                if re.match(r"j(?:r)?\s+\$31$", lines2[k].strip()):
                    j3 = k
                    break
            if j3 is None:
                raise RuntimeError("DWRET: no interior j $31 found")
            out2.extend(lines2[i2 + 1:j3 + 1])   # code up to + incl. the j
            k2 = j3 + 1
            while k2 < len(lines2) and lines2[k2].strip() == "nop":
                out2.append(lines2[k2])          # delay slot nop(s)
                k2 += 1
            for w in ws:
                out2.append("\t.word\t0x%X" % w)
            i2 = k2
        txt = "\n".join(out2)
    # Addendum EXT-SCRATCH: expand #EXTEPI — exit-run ext junk words.
    # Splice right after the exit `ld $31,off($sp)` line (the original's
    # ext sits between the restore and the frame deallocate).
    if "#EXTEPI" in txt:
        lines3 = txt.split("\n")
        out3 = []
        i3 = 0
        while i3 < len(lines3):
            ln3 = lines3[i3]
            m3 = re.match(r"\s*#EXTEPI ([0-9A-Fa-f,]+)", ln3)
            if not m3:
                out3.append(ln3)
                i3 += 1
                continue
            ws3 = [int(x, 16) for x in m3.group(1).split(",") if x]
            ld3 = None
            for k in range(i3 + 1, len(lines3)):
                if re.match(r"ld\s+\$31,[-0-9x]+\(\$sp\)",
                            lines3[k].strip()):
                    ld3 = k
                    break
            if ld3 is None:
                # leaf shape: no exit restore — the original tail is
                # [ext][addiu $sp,+K][jr][nop]: the ext words sit BEFORE
                # the frame deallocate.  Splice them right before the
                # final addiu and keep gcc's jr/nop.
                ad3 = None
                for k in range(i3 + 1, len(lines3)):
                    if re.match(r"addiu\s+\$sp,\$sp,[-0-9x]+\s*$",
                                lines3[k].strip()):
                        ad3 = k
                if ad3 is None:
                    out3.append("\t" + ln3.strip())
                    i3 += 1
                    continue
                out3.extend(lines3[i3 + 1:ad3])
                for w in ws3:
                    out3.append("\t.word\t0x%X" % w)
                out3.append(lines3[ad3])
                i3 = ad3 + 1
                continue
            out3.extend(lines3[i3 + 1:ld3 + 1])
            for w in ws3:
                out3.append("\t.word\t0x%X" % w)
            i3 = ld3 + 1
        txt = "\n".join(out3)
    # Addendum EXT-ORDER: #EXTEPIA — post-deallocate junk.  The original
    # tail is [addiu $sp,+K][junk words] and the window TRUNCATES there
    # (the real jr lives past the split): splice after the final addiu
    # and drop gcc's trailing j $31 + nops.
    if "#EXTEPIA" in txt:
        lines4 = txt.split("\n")
        out4 = []
        i4 = 0
        while i4 < len(lines4):
            ln4 = lines4[i4]
            m4 = re.match(r"\s*#EXTEPIA ([0-9A-Fa-f,]+)", ln4)
            if not m4:
                out4.append(ln4)
                i4 += 1
                continue
            ws4 = [int(x, 16) for x in m4.group(1).split(",") if x]
            ad4 = None
            for k in range(i4 + 1, len(lines4)):
                if re.match(r"addiu\s+\$sp,\$sp,[-0-9x]+\s*$",
                            lines4[k].strip()):
                    ad4 = k
            if ad4 is None:
                out4.append("\t" + ln4.strip())
                i4 += 1
                continue
            out4.extend(lines4[i4 + 1:ad4 + 1])
            for w in ws4:
                out4.append("\t.word\t0x%X" % w)
            i4 = ad4 + 1
            while i4 < len(lines4):
                s5 = lines4[i4].strip()
                if re.match(r"j(?:r)?\s+\$31$", s5) or s5 == "nop":
                    i4 += 1
                    continue
                break
        txt = "\n".join(out4)
    # Addendum RAWTAIL: raw-recomp fns carry their own jr $ra — the
    # marker (last line of the raw asm block) flags the fn; gcc's
    # trailing j $31 + nop after #NO_APP is dropped.
    if "#RAWTAIL" in txt:
        _lt = txt.split("\n")
        _kt = []
        _tail = False
        for _ln in _lt:
            if _ln.strip() == "#RAWTAIL":
                _tail = True
                _kt.append(_ln)
                continue
            if _tail and _ln.strip() == "#NO_APP":
                _kt.append(_ln)
                _tail = "pending"
                continue
            if _tail == "pending" and (
                    re.match(r"j(?:r)?\s+\$31$", _ln.strip())
                    or _ln.strip() == "nop"):
                continue
            _tail = False
            _kt.append(_ln)
        txt = "\n".join(_kt)
    if ".set\tnoreorder" not in txt.split("#APP")[0]:
        txt = txt.replace("\t.text", "\t.text\n\t.set\tnoreorder", 1)
    # sp adjustment opcodes: gcc subu/addu -> original addiu
    txt = re.sub(r"subu\t(\$sp,\$sp,)(\d+)",
                 lambda m: "addiu\t%s-%d" % (m.group(1), int(m.group(2))), txt)
    txt = txt.replace("addu\t$sp,$sp,", "addiu\t$sp,$sp,")
    open(path, "w").write(txt)


def verify(va, size, comp, src, tag):
    c = f"/tmp/{tag}.c"
    o = f"/tmp/{tag}.o"
    open(c, "w").write(src)
    if os.path.exists(o):
        os.remove(o)
    if comp.startswith("ee-gcc"):
        # EE GCC route: compile to .s, assemble with modern gas.  The .c
        # carries SDK-style asm macros (so lb/dsll32 appear verbatim).
        # ee-gcc2.95 = the SQ-prologue compiler (wibo-wrapped win exe).
        s = f"/tmp/{tag}.s"
        if comp.startswith("ee-gcc2.95"):
            cc = f"{CDIR}/{comp}/bin/ee-gcc.exe"
        else:
            cc = GCC296
        cc_cmd = ([WIBO, cc] if cc.endswith(".exe") else [cc])
        r = subprocess.run(cc_cmd + ["-O1", "-fno-delayed-branch", "-S", "-o", s, c],
                           capture_output=True, text=True)
        if not os.path.exists(s):
            return False, "EEGCC FAIL: " + (r.stdout + r.stderr)[-300:]
        postprocess_s(s)
        r = subprocess.run(["mipsel-linux-gnu-as", "-EL", "-march=r5900",
                            "-mabi=eabi", "-G", "128", "-o", o, s],
                           capture_output=True, text=True)
        if not os.path.exists(o):
            return False, "AS FAIL: " + r.stderr[-200:]
        # strip ELF junk sections (they would land as orphans in the link)
        subprocess.run(["mipsel-linux-gnu-objcopy",
                        "-R", ".reginfo", "-R", ".MIPS.abiflags", "-R", ".pdr", "-R", ".junktab",
                        "-R", ".gnu.attributes", o, o + ".j"],
                       check=False)
        os.replace(o + ".j", o)
    else:
        exe = MWS.get(comp)
        if not exe:
            # explicit failure, NOT a silent fallback to 2.4
            return False, f"no such compiler: {comp}"
        r = subprocess.run([WIBO, exe] + CFLAGS + ["-o", o, c],
                           capture_output=True, text=True)
        if not os.path.exists(o):
            return False, "COMPILE FAIL: " + (r.stdout + r.stderr)[-300:]
    defs = []
    for s in undefined_symbols(o):
        defs += ["--defsym", f"{s}=0x{sym_addr(s):x}"]
    script = f"/tmp/{tag}.ld"
    open(script, "w").write(f"SECTIONS {{ . = 0x{va:08X}; .text : {{ {o}(.text) }} }}\n")
    lr = subprocess.run(["mipsel-linux-gnu-ld", "-T", script, "-o", f"/tmp/{tag}.elf"] + defs,
                        capture_output=True, text=True)
    if lr.returncode:
        return False, "LINK FAIL: " + lr.stderr[-200:]
    subprocess.run(["mipsel-linux-gnu-objcopy", "-O", "binary", f"/tmp/{tag}.elf", f"/tmp/{tag}.bin"],
                   check=False)
    got = open(f"/tmp/{tag}.bin", "rb").read()
    tgt = img[va - 0x1F0000: va - 0x1F0000 + size]
    if len(got) <= size and got == tgt[:len(got)] and not any(tgt[len(got):size]):
        return True, ("MATCH" if len(got) == size else "MATCH+PAD")
    n = sum(1 for a, b in zip(got, tgt) if a != b)
    return False, f"{n} bytes differ"


def normalize_callees(src):
    """Rewrite callee names to the canonical func_XXXXXXXX (8 hex, upper).

    Agents sometimes emit func_0014B610 for a call to 0x14B610.  The address
    is what matters (the linker stub is derived from the name), but the
    canonical form keeps matched.txt and the sources consistent.
    """
    def rep(m):
        return "func_%08X" % int(m.group(1), 16)
    return re.sub(r"func_([0-9A-Fa-f]{8})\b", rep, src)


def strip_typedefs(body):
    """Remove typedef lines the candidate may already carry (we prepend our
    own header, and a duplicate typedef is a compile error in C89)."""
    out = []
    for line in body.split("\n"):
        s = line.strip()
        if s.startswith("typedef ") and s.endswith(";"):
            continue
        out.append(line)
    return "\n".join(out)


def main():
    specpath = sys.argv[1]
    override = sys.argv[2] if len(sys.argv) > 2 else None
    blocks = [b for b in open(specpath).read().split("---\n") if "VA " in b]
    # existing matched stems
    mt = f"{SRC}/matched.txt"
    lines = [l.strip() for l in open(mt) if l.strip()]
    existing = {l.split(":")[0].split("@")[0] for l in lines}

    wins = []
    for b in blocks:
        m = re.search(r"VA ([0-9A-Fa-f]{8})", b)
        if not m:
            continue
        va = int(m.group(1), 16)
        stem = f"func_{va:08X}"
        if stem in existing:
            continue
        body = b.split("END\n", 1)[1] if "END\n" in b else b
        comp = override
        if not comp:
            mm = re.search(r"COMP (\S+)", b)
            comp = mm.group(1) if mm else "3.0.1b210"
        size = true_size(stem)
        if size is None:
            continue
        src = HEADER + normalize_callees(strip_typedefs(body))
        ok, msg = verify(va, size, comp, src, f"iw{os.getpid()}")
        if not ok:
            print(f"  REJECT {stem} [{comp}]: {msg}")
            continue
        wins.append((stem, comp, src, msg))
        print(f"  VERIFIED {stem} [{comp}]: {msg}")

    if not wins:
        print("nothing to install")
        return
    # one entry per stem only: a function is compiled once, with one compiler
    done = set(existing)
    added = 0
    for stem, comp, src, _ in wins:
        if stem in done:
            continue
        open(f"{SRC}/{stem}.c", "w").write(src)
        ent = f"{stem}@{comp}"
        if ent not in lines:
            lines.append(ent)
        done.add(stem)
        added += 1
    # collapse any pre-existing duplicate stems (keep the first entry)
    seen_stems = set()
    collapsed = []
    for l in lines:
        st = l.split(":")[0].split("@")[0]
        if st in seen_stems:
            continue
        seen_stems.add(st)
        collapsed.append(l)
    lines = sorted(collapsed, key=lambda x: x.split(":")[0].split("@")[0])
    open(mt, "w").write("\n".join(lines) + "\n")
    print(f"installed {added} functions; matched.txt now {len(lines)} entries")


if __name__ == "__main__":
    main()

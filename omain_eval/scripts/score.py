"""Strict scorer. mode=assert: candidate function + benchmark test main; pass = exit 0.
mode=ref: candidate whole-program C vs reference (stdout, stderr, exit code all equal)."""
import argparse, json, subprocess, tempfile, pathlib, re
from common import ROOT, read_jsonl, append, done_ids, BENCH_DIR
PRELUDE = ("#include <stdio.h>\n#include <stdlib.h>\n#include <math.h>\n#include <string.h>\n#include <stdbool.h>\n#include <assert.h>\n#include <stdint.h>\n"
 "typedef unsigned char byte; typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;\n"
 "typedef unsigned int undefined4; typedef unsigned long undefined8; typedef unsigned long ulong; typedef unsigned int uint; typedef unsigned short ushort;\n"
 "typedef long long longlong; typedef unsigned long long ulonglong;\n")
import resource, os
def _limits():
    resource.setrlimit(resource.RLIMIT_AS, (2 * 2**30, 2 * 2**30)); resource.setrlimit(resource.RLIMIT_CPU, (10, 10))
    resource.setrlimit(resource.RLIMIT_FSIZE, (16 * 2**20, 16 * 2**20)); resource.setrlimit(resource.RLIMIT_NPROC, (64, 64)); os.setsid()
def run(cmd, timeout=10, inp=None):
    # F1: output goes to temp files, not pipes, so RLIMIT_FSIZE (16 MB) caps it; pipes let score.py itself grow to 9 GB (OOM).
    with tempfile.TemporaryFile() as fo, tempfile.TemporaryFile() as fe:
        try:
            p = subprocess.run(cmd, stdout=fo, stderr=fe, timeout=timeout, input=inp, preexec_fn=_limits)
        except subprocess.TimeoutExpired:
            return "timeout", b"", b""
        fo.seek(0); fe.seek(0)
        return p.returncode, fo.read(), fe.read()
def score_assert(meta, code, opt_flag="-O0"):
    code = re.sub(r"```[a-z]*", "", code)
    with tempfile.TemporaryDirectory() as t:
        src = pathlib.Path(t) / "c.c"
        # test_src contains `int main(){...}` that calls the function; candidate replaces original definition
        src.write_text(PRELUDE + code + "\n" + meta["test_src"] + "\n")
        c = subprocess.run(["gcc", opt_flag, "-w", "-o", t + "/b", str(src), "-lm"], capture_output=True, text=True)
        if c.returncode: return dict(compiled=False, passed=False, err=c.stderr[:2000], category="compile_error")
        rc, so, se = run([t + "/b"])
        cat = "pass" if rc == 0 else ("timeout" if rc == "timeout" else ("assert_fail" if rc == -6 else ("crash" if isinstance(rc, int) and rc < 0 else "wrong_exit")))
        return dict(compiled=True, passed=(rc == 0), rc=str(rc), category=cat)
def score_ref(meta, code):
    with tempfile.TemporaryDirectory() as t:
        src = pathlib.Path(t) / "c.c"; src.write_text(PRELUDE + code)
        c = subprocess.run(["gcc", "-O0", "-w", "-o", t + "/b", str(src), "-lm"], capture_output=True, text=True)
        if c.returncode: return dict(compiled=False, passed=False, lenient=False, err=c.stderr[:2000], category="compile_error")
        inp = meta.get("stdin", "").encode()
        rc, so, se = run([t + "/b"] + meta.get("args", []), inp=inp)
        ref = meta["ref"]
        o = so.decode(errors="replace") == ref["stdout"]; e = se.decode(errors="replace") == ref["stderr"]; x = rc == ref["rc"]
        cat = "pass" if (o and e and x) else ("timeout" if rc == "timeout" else ("crash" if isinstance(rc, int) and rc < 0 else ("wrong_stdout" if not o else ("wrong_stderr_only" if o and x else "wrong_exit"))))
        return dict(compiled=True, passed=o and e and x, lenient=o and x, rc=str(rc), category=cat)
if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("--mode", default="assert"); ap.add_argument("--cands", required=True); ap.add_argument("--out", required=True)
    ap.add_argument("--meta-dir", default=str(BENCH_DIR))
    a = ap.parse_args(); seen = done_ids(a.out)
    for c in read_jsonl(a.cands):
        if c["id"] in seen: continue
        meta = json.load(open(pathlib.Path(a.meta_dir) / c["id"] / "meta.json"))
        res = (score_assert if a.mode == "assert" else score_ref)(meta, c.get("code", "") or "")
        append(a.out, dict(id=c["id"], opt=meta["opt"], task=meta["task"], method=c.get("method"), **res,
                           seconds=c.get("seconds"), peak_vram_mb=c.get("peak_vram_mb"), attempts=c.get("attempts")))

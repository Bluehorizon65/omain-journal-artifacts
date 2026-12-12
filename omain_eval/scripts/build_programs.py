"""Whole-program benchmark from TheAlgorithms/C (MIT). Each self-contained .c with main() is compiled at -O0 and -O2,
run with no stdin (10 s), and its stdout/stderr/exit code are stored as the reference. Programs that need input,
fail, time out, or have non-deterministic output (run twice, must match) are excluded and listed."""
import subprocess, pathlib, json, tempfile, sys, argparse
from common import ROOT, RES, append
ap = argparse.ArgumentParser(); ap.add_argument("--src"); ap.add_argument("--name", default="programs"); ap.add_argument("--cc", default="gcc"); ap.add_argument("--strip", action="store_true")
a = ap.parse_args()
repo = pathlib.Path(a.src) if a.src else ROOT / "data" / "corpus_src" / "TheAlgorithms_C"
if not repo.exists():
    subprocess.run(["git", "clone", "-q", "--depth", "1", "https://github.com/TheAlgorithms/C", str(repo)], check=True)
out = ROOT / "data" / a.name; out.mkdir(parents=True, exist_ok=True)
idx = out / "index.jsonl"; idx.write_text(""); excl = []
for p in sorted(repo.rglob("*.c")):
    t = p.read_text(errors="ignore")
    if "int main" not in t: continue
    if any(x in t for x in ("scanf", "gets(", "fgets", "getchar", "#include \"", "pthread", "windows.h", "time(", "rand(")): excl.append((str(p), "input/dep/nondet")); continue
    for opt in ("O0", "O2"):
        d = out / f"{p.stem}_{opt}"; d.mkdir(exist_ok=True)
        (d / "src.c").write_text(t)
        c = subprocess.run([a.cc, f"-{opt}", "-w", "-o", str(d / "bin"), str(d / "src.c"), "-lm"], capture_output=True, text=True)
        if c.returncode: excl.append((str(p), "compile")); continue
        runs = []
        for _ in range(2):
            try: r = subprocess.run([str(d / "bin")], capture_output=True, timeout=10, input=b"")
            except subprocess.TimeoutExpired: runs = None; break
            runs.append((r.stdout.decode(errors="replace"), r.stderr.decode(errors="replace"), r.returncode))
        if not runs or runs[0] != runs[1] or runs[0][2] != 0: excl.append((str(p), "run/nondet/nonzero")); continue
        asm = subprocess.run(["objdump", "-d", "--no-show-raw-insn", str(d / "bin")], capture_output=True, text=True).stdout
        (d / "asm_full.txt").write_text(asm)
        if a.strip: subprocess.run(["strip", str(d / "bin")])
        meta = dict(id=d.name, task=p.stem, func_name="main", opt=opt, dir=str(d), ref=dict(stdout=runs[0][0], stderr=runs[0][1], rc=runs[0][2]), args=[], stdin="")
        (d / "meta.json").write_text(json.dumps(meta)); append(idx, dict(id=d.name, dir=str(d), func_name="main", opt=opt, task=p.stem))
(RES / f"T02b_{a.name}_excluded.txt").write_text("\n".join(f"{a}\t{b}" for a, b in excl))
print("programs indexed", sum(1 for _ in open(idx)), "excluded", len(excl))

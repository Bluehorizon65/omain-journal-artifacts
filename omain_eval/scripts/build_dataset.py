"""Build HumanEval-Decompile benchmark. Source: JSON list from the LLM4Decompile repo (fields task_id,type,c_func,c_test,input_asm_prompt).
Variants: --cc gcc|clang  --strip (strip symbols; function located by address list kept in meta)  --name bench|bench_clang|bench_stripped"""
import argparse, json, subprocess, pathlib, re, urllib.request
from common import ROOT, RES, append
URL = "https://raw.githubusercontent.com/albertan017/LLM4Decompile/85b364bf093eb2ee4f3687cfe38a203fca89f23e/legacy-test/decompile-eval-executable-gcc-obj.json"  # pinned commit (old main/decompile-eval/ path is 404)
PRELUDE = "#include <stdio.h>\n#include <stdlib.h>\n#include <math.h>\n#include <string.h>\n#include <stdbool.h>\n#include <assert.h>\n"
ap = argparse.ArgumentParser(); ap.add_argument("--local"); ap.add_argument("--limit", type=int, default=0)
ap.add_argument("--cc", default="gcc"); ap.add_argument("--strip", action="store_true"); ap.add_argument("--name", default="bench")
ap.add_argument("--opts", nargs="+", default=["O0", "O1", "O2", "O3"])
a = ap.parse_args()
cache = ROOT / "data" / "decompile-eval.json"
if a.local: rows = json.load(open(a.local))
else:
    if not cache.exists():
        cache.parent.mkdir(exist_ok=True); urllib.request.urlretrieve(URL, cache)
    rows = json.load(open(cache))
print("rows", len(rows), "fields", list(rows[0].keys()))
out = ROOT / "data" / a.name; out.mkdir(parents=True, exist_ok=True)
excluded = []; idx = out / "index.jsonl"; idx.write_text(""); n = 0
for i, r in enumerate(rows):
    opt = str(r.get("type", "O0")); opt = opt if opt.startswith("O") else f"O{opt}"
    if opt not in a.opts: continue
    if a.limit and n >= a.limit: break
    func, test = r["c_func"], r["c_test"]; tid = r.get("task_id", i)
    m = re.findall(r"\b(func0|[A-Za-z_]\w*)\s*\([^;{)]*\)\s*\{", func)
    name = "func0" if "func0" in func else (m[-1] if m else f"f{tid}")
    d = out / f"{tid:04d}_{opt}"; d.mkdir(exist_ok=True)
    (d / "src.c").write_text(PRELUDE + func + "\n" + test + "\n")
    cp = subprocess.run([a.cc, f"-{opt}", "-o", str(d / "bin"), str(d / "src.c"), "-lm"], capture_output=True, text=True)
    if cp.returncode: excluded.append((d.name, "compile")); continue
    try: rp = subprocess.run([str(d / "bin")], capture_output=True, timeout=10)
    except subprocess.TimeoutExpired: excluded.append((d.name, "timeout")); continue
    if rp.returncode: excluded.append((d.name, "orig_test_fail")); continue
    asm = subprocess.run(["objdump", "-d", "--no-show-raw-insn", str(d / "bin")], capture_output=True, text=True).stdout
    mm = re.search(rf"<{re.escape(name)}>:\n(.*?)(?:\n\n|\Z)", asm, re.S)
    (d / "asm.txt").write_text(f"<{name}>:\n" + (mm.group(1) if mm else ""))
    (d / "asm_prompt_official.txt").write_text(r.get("input_asm_prompt", ""))
    if a.strip: subprocess.run(["strip", str(d / "bin")])
    meta = dict(id=d.name, task=tid, func_name=name, opt=opt, cc=a.cc, stripped=a.strip, dir=str(d), func_src=func, test_src=test)
    (d / "meta.json").write_text(json.dumps(meta)); append(idx, dict(id=d.name, dir=str(d), func_name=name, opt=opt, task=tid)); n += 1
(RES / f"T02_{a.name}_excluded.txt").write_text("\n".join(f"{x}\t{y}" for x, y in excluded))
print("indexed", n, "excluded", len(excluded))

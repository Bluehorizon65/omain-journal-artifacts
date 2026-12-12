import argparse, json, subprocess, time, pathlib, tempfile, shutil
from common import ROOT, read_jsonl, append, done_ids, BENCH_DIR
ap = argparse.ArgumentParser(); ap.add_argument("--ghidra", required=True); ap.add_argument("--out", required=True)
a = ap.parse_args(); seen = done_ids(a.out)
script_dir = pathlib.Path(__file__).parent
for r in read_jsonl(BENCH_DIR / "index.jsonl"):
    if r["id"] in seen: continue
    d = pathlib.Path(r["dir"]); proj = tempfile.mkdtemp(); outp = d / "ghidra.c"
    t0 = time.time()
    p = subprocess.run([f"{a.ghidra}/support/analyzeHeadless", proj, "p", "-import", str(d / "bin"),
        "-scriptPath", str(script_dir), "-postScript", "GhidraDecompileFunc.java", r["func_name"], str(outp),
        "-deleteProject", "-noanalysis" if False else "-analysisTimeoutPerFile", "120"], capture_output=True, text=True)
    code = outp.read_text() if outp.exists() else ""
    append(a.out, dict(id=r["id"], method="ghidra", code=code, seconds=time.time() - t0, peak_vram_mb=0, ok=bool(code)))
    shutil.rmtree(proj, ignore_errors=True)

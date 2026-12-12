import json, os, random, time, pathlib
ROOT = pathlib.Path(__file__).resolve().parents[2]   # repo root
PACK = ROOT / "omain_eval"
RES = PACK / "results"; RES.mkdir(parents=True, exist_ok=True)
SEED = 1234
def seed_all(s=SEED):
    random.seed(s)
    try:
        import numpy as np; np.random.seed(s)
    except Exception: pass
    try:
        import torch; torch.manual_seed(s); torch.cuda.manual_seed_all(s)
    except Exception: pass
def done_ids(path, key="id"):
    p = pathlib.Path(path)
    if not p.exists(): return set()
    out = set()
    for l in p.read_text().splitlines():
        try: out.add(json.loads(l)[key])
        except Exception: pass
    return out
def append(path, obj):
    with open(path, "a") as f:
        f.write(json.dumps(obj) + "\n"); f.flush()
def read_jsonl(path):
    return [json.loads(l) for l in open(path) if l.strip()]

BENCH_DIR = ROOT / "data" / os.environ.get("BENCH", "bench")   # set BENCH=bench_clang etc. to switch variants


def memcap(limit="6G"):
    """D33: re-run this script inside a user systemd scope with MemoryMax=limit (no sudo). Omain executes the programs it
    generates without a memory limit; on 2026-12-09 some grabbed ~11.7 GB and the kernel OOM-killed them and Ollama.
    Inside the scope a runaway program is killed by the scope's own OOM handling and Ollama/the chain are untouched."""
    import sys, shutil
    if os.environ.get("OMAIN_MEMCAP") or not shutil.which("systemd-run"):
        return
    os.environ["OMAIN_MEMCAP"] = limit
    os.execvp("systemd-run", ["systemd-run", "--user", "--scope", "-q", "-p", f"MemoryMax={limit}", "-p", "MemorySwapMax=0", "-p", "OOMPolicy=continue",
                              sys.executable, *sys.argv])


def load_scored():
    """D34: scored results for analysis. Drops Phase A smoke files and own9 (own report). Each <X>_plus_omain file
    (Omain repair of X's FAILED samples only) is merged with X into '<X>+omain_repair' over X's full sample set:
    passed = X passed OR Omain's repair passed."""
    import glob, pathlib, pandas as pd
    S = {}
    for f in glob.glob(str(RES / "*_scored.jsonl")):
        n = pathlib.Path(f).stem.replace("_scored", "")
        if not (n.startswith("phaseA") or n == "own9"):
            S[n] = pd.read_json(f, lines=True)
    for k in [k for k in S if k.endswith("_plus_omain")]:
        base, rep = S[k[: -len("_plus_omain")]].set_index("id"), S.pop(k).set_index("id")
        fixed = rep.index[rep.passed.astype(bool)].intersection(base.index)
        comb = base.copy(); comb.loc[fixed, "passed"] = True; comb.loc[fixed, "category"] = "pass"; comb.loc[fixed, "compiled"] = True
        S[k[: -len("_plus_omain")] + "+omain_repair"] = comb.reset_index()
    return S

"""F3 option B test (writes only to work/fixcheck/optB): Omain gets a binary with ONLY the target function and an
empty main (same compiler and -O level as the benchmark), so it sees no test code. Usage: f3_option_b.py N
(first N ids of data/subset164.txt). Resumable."""
import json, subprocess, sys
from common import ROOT, append, done_ids, seed_all
from score import PRELUDE
from omain_adapter import omain_decompile
seed_all()
W = ROOT / "omain_eval/work/fixcheck/optB"; W.mkdir(parents=True, exist_ok=True)
out = W / "omain_optB_candidates.jsonl"; seen = done_ids(out)
ids = (ROOT / "data/subset164.txt").read_text().split()[: int(sys.argv[1])]
for i in ids:
    if i in seen: continue
    meta = json.load(open(ROOT / f"data/bench/{i}/meta.json")); d = W / i; d.mkdir(exist_ok=True)
    (d / "src.c").write_text(PRELUDE + meta["func_src"] + "\nint main(void) { return 0; }\n")
    subprocess.run(["gcc", f"-{meta['opt']}", "-o", str(d / "bin"), str(d / "src.c"), "-lm"], check=True, capture_output=True)
    try:
        o = omain_decompile(str(d / "bin"), meta["func_name"], str(ROOT / f"data/bench/{i}/asm.txt"))
        append(out, dict(id=i, method="omain_optB", **o))
    except Exception as e:  # noqa: BLE001
        append(out, dict(id=i, method="omain_optB", code="", unsupported=True, error=repr(e)[:500]))

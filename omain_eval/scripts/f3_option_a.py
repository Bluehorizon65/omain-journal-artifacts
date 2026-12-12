"""F3 option A (prototype, writes only to work/fixcheck/): from each saved Omain candidate remove the definitions of
functions that the benchmark's test code also defines (test helpers Omain lifted from the whole binary, e.g. issame),
so they no longer clash with the scorer's copy. The target function and Omain's other code are kept unchanged."""
import json, re, sys
from pathlib import Path
from common import RES, ROOT, read_jsonl
sys.path.insert(0, str(ROOT))
from phase2_engine.dataset_synthesizer import extract_c_function
DEF = re.compile(r"^[A-Za-z_][\w \t\*]*?\b([A-Za-z_]\w*)\s*\([^;{}]*\)\s*\{", re.M)
out = ROOT / "omain_eval/work/fixcheck/omain_optA_candidates.jsonl"; out.write_text("")
idx = {r["id"]: r for r in read_jsonl(ROOT / "data/bench/index.jsonl")}
n_changed = 0
with open(out, "a") as f:
    for c in read_jsonl(RES / "omain_candidates.jsonl"):
        meta = json.load(open(f'{idx[c["id"]]["dir"]}/meta.json'))
        helpers = {m for m in DEF.findall(meta["test_src"]) if m not in ("main", meta["func_name"])}
        code = c["code"]
        for h in helpers:
            body = extract_c_function(code, h)
            if body: code = code.replace(body, ""); n_changed += 1
        f.write(json.dumps(dict(c, code=code)) + "\n")
print("helper definitions removed:", n_changed)

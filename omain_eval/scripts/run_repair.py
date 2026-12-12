import argparse, json, pathlib
from common import ROOT, read_jsonl, append, done_ids, seed_all, BENCH_DIR, memcap
memcap()  # D33
from omain_adapter import omain_repair
ap = argparse.ArgumentParser(); ap.add_argument("--in", dest="inp", required=True, help="candidates jsonl (with code)")
ap.add_argument("--scored", required=True, help="scored jsonl; only failed ids are repaired")
ap.add_argument("--out", required=True); ap.add_argument("--max-attempts", type=int, default=3)
a = ap.parse_args(); seed_all(); seen = done_ids(a.out)
failed = {r["id"] for r in read_jsonl(a.scored) if not r["passed"]}
for c in read_jsonl(a.inp):
    if c["id"] in seen or c["id"] not in failed: continue
    meta = json.load(open(BENCH_DIR / c["id"] / "meta.json"))
    o = omain_repair(c["code"], meta["func_name"], a.max_attempts)
    append(a.out, dict(id=c["id"], method=f'{c["method"]}+omain_repair{a.max_attempts}', **o))

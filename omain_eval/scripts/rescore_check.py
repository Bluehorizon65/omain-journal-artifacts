"""F1 check: re-score saved candidates with the current score.py into work/fixcheck/ and compare each sample's
category with the existing *_scored.jsonl. Usage: BENCH=... python rescore_check.py NAME [NAME...] (NAME = results/NAME_candidates.jsonl)."""
import sys, json, subprocess, collections
from common import RES, ROOT, read_jsonl
W = ROOT / "omain_eval" / "work" / "fixcheck"; W.mkdir(parents=True, exist_ok=True)
for n in sys.argv[1:]:
    new = W / f"{n}_rescored.jsonl"
    subprocess.run([sys.executable, str(ROOT / "omain_eval/scripts/score.py"), "--cands", str(RES / f"{n}_candidates.jsonl"), "--out", str(new)], check=True, capture_output=True)
    old = {r["id"]: r["category"] for r in read_jsonl(RES / f"{n}_scored.jsonl")}
    nw = {r["id"]: r["category"] for r in read_jsonl(new)}
    diff = {i: (old[i], nw.get(i)) for i in old if old[i] != nw.get(i)}
    line = dict(name=n, old_rows=len(old), new_rows=len(nw), changed=len(diff), changes=dict(collections.Counter(map(str, diff.values()))), ids=sorted(diff)[:50])
    print(json.dumps(line)); open(RES / "F1_rescore_check.jsonl", "a").write(json.dumps(line) + "\n")

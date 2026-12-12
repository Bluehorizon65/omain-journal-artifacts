"""20-item guard: after a stage's dry run, check the output looks sane. usage: guard.py cands.jsonl [min_nonempty=0.7]"""
import sys, json
p = sys.argv[1]; thr = float(sys.argv[2]) if len(sys.argv) > 2 else 0.7
rows = [json.loads(l) for l in open(p) if l.strip()][:20]
if len(rows) < 5: sys.exit(f"guard: only {len(rows)} rows")
ok = sum(1 for r in rows if (r.get("code") or "").strip()) / len(rows)
print(f"guard: nonempty fraction {ok:.2f}")
sys.exit(0 if ok >= thr else 1)

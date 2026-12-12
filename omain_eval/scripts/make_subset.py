"""Fixed 164-sample subset: one sample per task, stratified across O0-O3 (41 each), seed 1234.
Written ONCE to data/subset164.txt (refuses to overwrite). --apply NAME makes data/NAME_sub164/ (index filtered to the
subset ids that exist in data/NAME, sample dirs symlinked) so scripts run on it via BENCH=NAME_sub164."""
import argparse, json, random, sys
from common import ROOT, SEED, read_jsonl

SUB = ROOT / "data" / "subset164.txt"
ap = argparse.ArgumentParser(); ap.add_argument("--apply"); a = ap.parse_args()

if not SUB.exists():
    rows = read_jsonl(ROOT / "data" / "bench" / "index.jsonl")
    avail = {}
    for r in rows:
        avail.setdefault(int(r["task"]), set()).add(r["opt"])
    opts = ["O0", "O1", "O2", "O3"]
    quota = {o: len(avail) // 4 for o in opts}
    for o in opts[: len(avail) % 4]:
        quota[o] += 1
    rng = random.Random(SEED)
    tasks = sorted(avail)
    rng.shuffle(tasks)
    tasks.sort(key=lambda t: len(avail[t]))  # stable: tasks with fewest available opts get their slot first
    pick = {}
    for t in tasks:
        choices = [o for o in opts if o in avail[t] and quota[o] > 0]
        o = rng.choice(choices)
        pick[t] = o
        quota[o] -= 1
    ids = sorted(f"{t:04d}_{o}" for t, o in pick.items())
    SUB.write_text("\n".join(ids) + "\n")
    print("wrote", SUB, len(ids), {o: sum(i.endswith(o) for i in ids) for o in opts})
elif not a.apply:
    sys.exit(f"{SUB} exists; it is frozen and never regenerated")

if a.apply:
    ids = set(SUB.read_text().split())
    src, dst = ROOT / "data" / a.apply, ROOT / "data" / f"{a.apply}_sub164"
    dst.mkdir(exist_ok=True)
    kept = [r for r in read_jsonl(src / "index.jsonl") if r["id"] in ids]
    with open(dst / "index.jsonl", "w") as f:
        for r in kept:
            f.write(json.dumps(r) + "\n")
            link = dst / r["id"]
            if not link.exists():
                link.symlink_to(src / r["id"])
    missing = sorted(ids - {r["id"] for r in kept})
    (ROOT / "omain_eval" / "results" / f"subset164_{a.apply}_missing.txt").write_text("\n".join(missing))
    print(f"{dst.name}: {len(kept)} of {len(ids)} subset ids present ({len(missing)} missing, listed in results)")

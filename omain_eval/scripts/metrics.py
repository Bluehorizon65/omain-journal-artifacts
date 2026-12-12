"""Secondary metrics for every scored method vs the ORIGINAL source: compile rate, token edit-similarity, length ratio,
cyclomatic-complexity ratio (lizard if installed), identifier overlap. Output results/metrics.csv"""
import sys, re, json, glob, pathlib, difflib, csv
from common import RES, BENCH_DIR, read_jsonl
try:
    import lizard
except ImportError: lizard = None
tokre = re.compile(r"[A-Za-z_]\w*|\d+|[^\s\w]")
def toks(s): return tokre.findall(re.sub(r"/\*.*?\*/|//[^\n]*", "", s, flags=re.S))
def ccn(s):
    if lizard:
        fs = lizard.analyze_file.analyze_source_code("x.c", s).function_list
        return sum(f.cyclomatic_complexity for f in fs) or 1
    return 1 + len(re.findall(r"\b(if|for|while|case)\b|&&|\|\||\?", s))
rows = []
for sf in glob.glob(str(RES / "*_scored.jsonl")):
    method = pathlib.Path(sf).stem.replace("_scored", ""); cf = sf.replace("_scored", "_candidates")
    if not pathlib.Path(cf).exists(): continue
    cands = {c["id"]: c.get("code", "") for c in read_jsonl(cf)}
    for s in read_jsonl(sf):
        meta = json.load(open(BENCH_DIR / s["id"] / "meta.json")); orig = meta.get("func_src", ""); code = cands.get(s["id"], "")
        if not orig or not code: continue
        a, b = toks(orig), toks(code)
        ida, idb = set(t for t in a if re.match(r"[A-Za-z_]", t)), set(t for t in b if re.match(r"[A-Za-z_]", t))
        rows.append(dict(method=method, id=s["id"], opt=s["opt"], passed=s["passed"], compiled=s["compiled"],
            edit_sim=difflib.SequenceMatcher(None, a, b, autojunk=False).ratio(), len_ratio=len(b) / max(1, len(a)),
            ccn_ratio=ccn(code) / max(1, ccn(orig)), ident_jaccard=len(ida & idb) / max(1, len(ida | idb))))
if rows:
    with open(RES / "metrics.csv", "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0])); w.writeheader(); w.writerows(rows)
print("metric rows", len(rows))

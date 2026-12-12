"""Counts the drafts quote that are not already a column in omain_eval/tables. Reads omain_eval/results only.
Output: evidence/derived_counts.json"""
import json, pathlib, collections
R = pathlib.Path(__file__).resolve().parents[1] / "results"
L = lambda f: [json.loads(l) for l in open(R / f)]
s, c, g = L("omain_scored.jsonl"), L("omain_candidates.jsonl"), L("ghidra_scored.jsonl")
out = dict(
    omain_n=len(s), omain_compiled=sum(r["compiled"] for r in s), ghidra_compiled=sum(r["compiled"] for r in g),
    omain_categories=collections.Counter(r["category"] for r in s),
    omain_compile_errors_too_many_arguments=sum("too many arguments" in (r.get("err") or "") for r in s),
    omain_self_verified=sum(bool(r.get("behavior_verified")) for r in c),
    ghidra_categories=collections.Counter(r["category"] for r in g),
)
json.dump(out, open(pathlib.Path(__file__).resolve().parents[0] / "derived_counts.json", "w"), indent=1)
print(out)

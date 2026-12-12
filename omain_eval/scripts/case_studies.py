"""Dump qualitative case studies: for k sample ids (default: 3 where Omain passes & Ghidra fails, 3 reverse, 3 both fail), write
results/case_studies.md with ORIGINAL | Ghidra | LLM4Decompile | Omain code and the failure category. Usage: case_studies.py"""
import json, glob, pathlib, random
from common import RES, BENCH_DIR, read_jsonl, seed_all
seed_all()
def load(name):
    s, c = RES / f"{name}_scored.jsonl", RES / f"{name}_candidates.jsonl"
    return ({r["id"]: r for r in read_jsonl(s)}, {r["id"]: r.get("code", "") for r in read_jsonl(c)}) if s.exists() and c.exists() else ({}, {})
M = {n: load(n) for n in ["omain", "ghidra", "llm4d_1p3b"]}
om, gh = M["omain"][0], M["ghidra"][0]
ids = [i for i in om if i in gh]
groups = {"Omain passes, Ghidra fails": [i for i in ids if om[i]["passed"] and not gh[i]["passed"]],
          "Ghidra passes, Omain fails": [i for i in ids if gh[i]["passed"] and not om[i]["passed"]],
          "Both fail": [i for i in ids if not om[i]["passed"] and not gh[i]["passed"]]}
out = ["# Case studies (auto-selected, seed 1234)\n"]
for title, lst in groups.items():
    out.append(f"\n## {title} (n={len(lst)})\n")
    for i in random.sample(lst, min(3, len(lst))):
        meta = json.load(open(BENCH_DIR / i / "meta.json")); out.append(f"### {i}\n**Original**\n```c\n{meta['func_src']}\n```")
        for n, (s, c) in M.items():
            if i in c: out.append(f"**{n}** ({s.get(i, {}).get('category')})\n```c\n{c[i][:1500]}\n```")
(RES / "case_studies.md").write_text("\n".join(out)); print("written")

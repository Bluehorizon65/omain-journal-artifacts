"""Build an Alpaca-style instruction dataset automatically, WITHOUT an LLM labeler (no label leakage / circularity):
instruction = 'Explain what this C function does.' ; input = function body (comment stripped); output = the function's own
leading doc comment (kept only if >= 8 words). Split BY FILE (not by function) into train/val/test = 80/10/10, seed 1234.
Writes data/instruct/{train,val,test}.json (alpaca format) and prints sizes."""
import json, re, random, pathlib, collections
from common import ROOT, seed_all
seed_all(); src = ROOT / "data" / "corpus_src"; out = ROOT / "data" / "instruct"; out.mkdir(parents=True, exist_ok=True)
pat = re.compile(r"(/\*\*?(?:(?!\*/).)*?\*/|(?://[^\n]*\n)+)\s*\n(?:static\s+|inline\s+)*[A-Za-z_][\w\s\*]*?\b(\w+)\s*\([^;{)]*\)\s*\{", re.S)
byfile = collections.defaultdict(list)
for p in src.rglob("*.c"):
    t = p.read_text(errors="ignore")
    for m in pat.finditer(t):
        j = m.end() - 1; d = 0
        while j < len(t):
            d += (t[j] == "{") - (t[j] == "}")
            if d == 0: break
            j += 1
        body = t[m.end(1) - 0:j + 1][m.end(1) - m.start(1):] if False else t[m.start(1) + len(m.group(1)):j + 1].strip()
        doc = re.sub(r"^\s*(/\*+|\*+/|\*|//)\s?", "", m.group(1), flags=re.M).strip()
        if len(doc.split()) >= 8 and 60 < len(body) < 2500:
            byfile[str(p)].append({"instruction": "Explain what this C function does.", "input": body, "output": doc})
files = sorted(byfile); random.shuffle(files); n = len(files)
split = {"train": files[:int(.8 * n)], "val": files[int(.8 * n):int(.9 * n)], "test": files[int(.9 * n):]}
for k, fs in split.items():
    rows = [r for f in fs for r in byfile[f]]; json.dump(rows, open(out / f"{k}.json", "w")); print(k, len(rows))

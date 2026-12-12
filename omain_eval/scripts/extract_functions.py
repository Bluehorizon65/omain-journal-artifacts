import re, sys, pathlib, json, hashlib
src, out = pathlib.Path(sys.argv[1]), sys.argv[2]
pat = re.compile(r"^[A-Za-z_][\w\s\*]*?\b(\w+)\s*\([^;{)]*\)\s*\{", re.M)
seen = set(); n = 0
with open(out, "w") as f:
    for p in src.rglob("*.c"):
        try: t = p.read_text(errors="ignore")
        except Exception: continue
        for m in pat.finditer(t):
            i = m.start(); depth = 0; j = m.end() - 1
            while j < len(t):
                depth += (t[j] == "{") - (t[j] == "}")
                if depth == 0: break
                j += 1
            body = t[i:j + 1]
            if not (80 < len(body) < 4000): continue
            h = hashlib.md5(body.encode()).hexdigest()
            if h in seen: continue
            seen.add(h); f.write(json.dumps(dict(name=m.group(1), file=str(p), code=body[:2000])) + "\n"); n += 1
print("functions", n)

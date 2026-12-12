"""F3 option B (D31): for each sample of data/NAME write funconly_bin = the target function + an empty main, built with
the sample's own compiler and -O level (and stripped if the sample is), so Omain sees no benchmark test code.
Usage: build_funconly.py NAME [NAME...]. Skips samples that already have funconly_bin."""
import json, subprocess, sys
from common import ROOT, read_jsonl
from score import PRELUDE
for name in sys.argv[1:]:
    n = 0
    for r in read_jsonl(ROOT / "data" / name / "index.jsonl"):
        d = ROOT / "data" / name / r["id"]; b = d / "funconly_bin"
        if b.exists(): continue
        m = json.load(open(d / "meta.json"))
        (d / "funconly.c").write_text(PRELUDE + m["func_src"] + "\nint main(void) { return 0; }\n")
        subprocess.run([m.get("cc", "gcc"), f"-{m['opt']}", "-o", str(b), str(d / "funconly.c"), "-lm"], check=True, capture_output=True)
        if m.get("stripped"): subprocess.run(["strip", str(b)], check=True)
        n += 1
    print(name, "built", n)

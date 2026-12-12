"""own9 case study (T02 step 3 / Q7): the paper's 9 archived reconstructions (grade, calculator, fibonacci x C/C++/Python)
on the 18 inputs of reviewer_package/verify_lifts.py, plus one fresh Omain (default budget) C lift per original binary.
Strict = stdout AND stderr AND exit code equal the original's; lenient = stdout and exit code (stderr ignored).
Frozen pack settings (not verify_lifts.py's -O1 / 5 s): 10 s timeout with the scorer's rlimits, gcc -O0 -w, g++ -O0 -w -std=c++17.
Writes data/own9/index.jsonl, results/own9_scored.jsonl, results/own9_summary.json. Resumable (Omain lifts cached)."""
import json, sys, tempfile, subprocess
from pathlib import Path
from common import ROOT, RES, append, read_jsonl, done_ids
from score import run

RP = ROOT / "reviewer_package"
PROGS = [("grade", RP / "runs/grade/grade_analyzer"), ("calculator", RP / "originals/calculator_O0.exe"),
         ("fibonacci", RP / "originals/fibonacci.exe")]


def inputs_for(name):  # exactly verify_lifts.py's inputs
    if name == "grade":
        return [c["stdin"] for c in json.loads((RP / "runs/grade/cases.json").read_text())]
    return ["10\n"] if name == "fibonacci" else ["20\n4\nA\n"]


def archived(name, lang):
    stem = ("lifted" if lang == "c" else "grade_analyzer") if name == "grade" else "input_binary_verified"
    return RP / "runs" / name / f"{stem}.{lang}"


def observe(cmd, stdin):
    rc, so, se = run([str(c) for c in cmd], inp=stdin.encode())
    return dict(stdout=so.decode(errors="replace"), stderr=se.decode(errors="replace"), rc=rc if rc == "timeout" else int(rc))


def build(lang, src, tmp):
    if lang == "py":
        return [sys.executable, str(src)], None
    exe = Path(tmp) / f"cand_{lang}"
    cc = ["gcc", "-O0", "-w"] if lang == "c" else ["g++", "-O0", "-w", "-std=c++17"]
    c = subprocess.run(cc + ["-o", str(exe), str(src), "-lm"], capture_output=True, text=True)
    return ([str(exe)], None) if c.returncode == 0 else (None, c.stderr[:1500])


def compare(ref, got):
    o, e, x = got["stdout"] == ref["stdout"], got["stderr"] == ref["stderr"], got["rc"] == ref["rc"]
    cat = "pass" if o and e and x else ("timeout" if got["rc"] == "timeout" else
          ("wrong_stdout" if not o else ("wrong_stderr_only" if x else "wrong_exit")))
    return dict(strict=o and e and x, lenient=o and x, category=cat)


def main():
    out_dir = ROOT / "data" / "own9"; out_dir.mkdir(parents=True, exist_ok=True)
    idx = []
    for name, orig in PROGS:
        for k, stdin in enumerate(inputs_for(name)):
            idx.append(dict(id=f"{name}_{k}", program=name, original=str(orig), stdin=stdin, ref=observe([orig], stdin)))
    with open(out_dir / "index.jsonl", "w") as f:
        for r in idx:
            f.write(json.dumps(r) + "\n")

    # fresh Omain lifts (GPU / Ollama), one per original binary, cached for resumability
    lifts = RES / "own9_omain_candidates.jsonl"
    from omain_adapter import omain_decompile
    for name, orig in PROGS:
        if name in done_ids(lifts):
            continue
        try:
            o = omain_decompile(orig, "main", None, None)
            append(lifts, dict(id=name, method="omain_default", code=o["full_code"], seconds=o["seconds"],
                               attempts=o["attempts"], behavior_verified=o["behavior_verified"], peak_vram_mb=o["peak_vram_mb"]))
        except Exception as e:  # noqa: BLE001
            append(lifts, dict(id=name, method="omain_default", code="", unsupported=True, error=repr(e)[:500]))
    fresh = {r["id"]: r for r in read_jsonl(lifts)}

    scored = RES / "own9_scored.jsonl"; scored.write_text("")
    with tempfile.TemporaryDirectory() as tmp:
        cands = [(n, f"archived_{lang}", lang, archived(n, lang)) for n, _ in PROGS for lang in ("c", "cpp", "py")]
        for name, _ in PROGS:
            src = Path(tmp) / f"omain_{name}.c"; src.write_text(fresh[name].get("code", ""))
            cands.append((name, "omain_default_c", "c", src))
        for prog, method, lang, src in cands:
            cmd, err = build(lang, src, tmp)
            for r in (x for x in idx if x["program"] == prog):
                row = dict(id=r["id"], program=prog, method=method, language=lang, stdin=r["stdin"])
                if cmd is None:
                    row.update(strict=False, lenient=False, category="compile_error", err=err)
                else:
                    got = observe(cmd, r["stdin"])
                    row.update(compare(r["ref"], got), got=got, ref=r["ref"])
                append(scored, row)

    rows = read_jsonl(scored)
    summary = {}
    for m in sorted({r["method"].split("_")[0] for r in rows}):
        sel = [r for r in rows if r["method"].startswith(m)]
        summary[m] = dict(runs=len(sel), strict=sum(r["strict"] for r in sel), lenient=sum(r["lenient"] for r in sel),
                          by_language={l: f'{sum(r["strict"] for r in sel if r["language"] == l)}/'
                                          f'{sum(1 for r in sel if r["language"] == l)}' for l in ("c", "cpp", "py")})
    (RES / "own9_summary.json").write_text(json.dumps(summary, indent=1))
    print(json.dumps(summary, indent=1))


if __name__ == "__main__":
    main()

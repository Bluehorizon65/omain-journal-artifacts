"""T03 scorer self-test. 20 random samples (seed 1234): original source as candidate must pass 100%;
broken candidates (compile error / runtime abort) must fail. Ref mode: strict vs lenient (stderr ignored)."""
import json, random
from common import RES, SEED, read_jsonl, BENCH_DIR
from score import score_assert, score_ref

rows = read_jsonl(BENCH_DIR / "index.jsonl")
random.seed(SEED)
sample = random.sample(rows, 20)
ABORT = "\n__attribute__((constructor)) static void _selftest_break(void) { abort(); }\n"
res = []
for r in sample:
    meta = json.load(open(f'{r["dir"]}/meta.json'))
    res.append(dict(id=r["id"],
                    original=score_assert(meta, meta["func_src"]),
                    broken_compile=score_assert(meta, "int " + meta["func_name"] + "( {"),
                    broken_runtime=score_assert(meta, meta["func_src"] + ABORT)))

prog = '#include <stdio.h>\nint main(void){ printf("out\\n"); fprintf(stderr, "%s\\n"); return 3; }\n'
ref_meta = dict(ref=dict(stdout="out\n", stderr="err\n", rc=3))
ref = dict(identical=score_ref(ref_meta, prog % "err"),
           stderr_differs=score_ref(ref_meta, prog % "other"),
           stdout_differs=score_ref(ref_meta, prog.replace('"out', '"OUT') % "err"))

summary = dict(
    n=len(res),
    original_pass=sum(x["original"]["passed"] for x in res),
    broken_compile_fail=sum(not x["broken_compile"]["passed"] for x in res),
    broken_runtime_fail=sum(not x["broken_runtime"]["passed"] for x in res),
    ref_identical_strict=ref["identical"]["passed"], ref_identical_lenient=ref["identical"]["lenient"],
    ref_stderr_differs_strict=ref["stderr_differs"]["passed"], ref_stderr_differs_lenient=ref["stderr_differs"]["lenient"],
    ref_stdout_differs_strict=ref["stdout_differs"]["passed"], ref_stdout_differs_lenient=ref["stdout_differs"]["lenient"])
ok = (summary["original_pass"] == 20 and summary["broken_compile_fail"] == 20 and summary["broken_runtime_fail"] == 20
      and ref["identical"]["passed"] and not ref["stderr_differs"]["passed"] and ref["stderr_differs"]["lenient"]
      and not ref["stdout_differs"]["passed"] and not ref["stdout_differs"]["lenient"])
summary["SELFTEST"] = "PASS" if ok else "FAIL"
json.dump(dict(summary=summary, samples=res, ref_mode=ref, seed=SEED), open(RES / "T03_selftest.json", "w"), indent=1)
print(json.dumps(summary, indent=1))
raise SystemExit(0 if ok else 1)

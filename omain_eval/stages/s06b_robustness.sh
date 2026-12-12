source "$(dirname "$0")/common.sh"
grep -q NotImplementedError omain_eval/scripts/omain_adapter.py && { echo "adapter not wired"; exit 1; }
$PY/build_dataset.py --cc clang --name bench_clang
$PY/build_dataset.py --strip --name bench_stripped || true
$PY/build_funconly.py bench_clang bench_stripped   # F3 option B (D31)
$PY/make_subset.py --apply bench_clang
$PY/make_subset.py --apply bench_stripped || true
for v in clang stripped; do
  export BENCH=bench_${v}_sub164   # frozen subset164 (decision Q4)
  $PY/run_ghidra.py --ghidra "$HOME/tools/ghidra" --out $R/ghidra__${v}_candidates.jsonl && $PY/score.py --cands $R/ghidra__${v}_candidates.jsonl --out $R/ghidra__${v}_scored.jsonl || true
  $PY/run_omain.py --out $R/omain__${v}_candidates.jsonl && $PY/score.py --cands $R/omain__${v}_candidates.jsonl --out $R/omain__${v}_scored.jsonl || true
done
unset BENCH
# fresh programs (written by the CLI in Phase A into data/fresh_src) and variants
[ -d data/fresh_src ] && $PY/build_programs.py --src data/fresh_src --name fresh || true

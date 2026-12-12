source "$(dirname "$0")/common.sh"
grep -q NotImplementedError omain_eval/scripts/omain_adapter.py && { echo "adapter not wired"; exit 1; }
for t in 0 1 2 3; do
  BENCH=bench_sub164 $PY/run_omain.py --max-attempts $t --out $R/omain_t${t}_candidates.jsonl
  BENCH=bench_sub164 $PY/score.py --cands $R/omain_t${t}_candidates.jsonl --out $R/omain_t${t}_scored.jsonl
done
for b in ghidra llm4d_end1p3b; do   # F4: was llm4d_1p3b (no such file)
  [ -f $R/${b}_scored.jsonl ] || continue
  $PY/run_repair.py --in $R/${b}_candidates.jsonl --scored $R/${b}_scored.jsonl --out $R/${b}_repaired_candidates.jsonl --max-attempts 3
  $PY/score.py --cands $R/${b}_repaired_candidates.jsonl --out $R/${b}_plus_omain_scored.jsonl
done

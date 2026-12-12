source "$(dirname "$0")/common.sh"
for spec in "llm4d_end6p7b4bit LLM4Binary/llm4decompile-6.7b-v1.5 end" "llm4d_ref6p7b4bit LLM4Binary/llm4decompile-6.7b-v2 ref --ghidra $R/ghidra_candidates.jsonl"; do
  set -- $spec; n=$1; m=$2; k=$3; shift 3; OUT=$R/${n}_candidates.jsonl
  disk_ok 14 $n $R/T05_failures.txt || continue
  if $PY/llm4decompile_run.py --model $m --kind $k --4bit --out $OUT "$@"; then $PY/score.py --cands $OUT --out $R/${n}_scored.jsonl; else echo "$n failed or OOM (recorded as a resource finding)" >> $R/T05_failures.txt; fi
  $PY/purge_model.py $m   # disk budget
done

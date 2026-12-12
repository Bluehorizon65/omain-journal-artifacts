source "$(dirname "$0")/common.sh"
run() { # name model kind extra...
  n=$1; m=$2; k=$3; shift 3; OUT=$R/${n}_candidates.jsonl
  [ -s $OUT ] || disk_ok 3 $n $R/T05_failures.txt || return 0
  if [ ! -s $OUT ]; then $PY/llm4decompile_run.py --model $m --kind $k --out $OUT --limit 20 "$@" || { echo "$n failed (recorded)" >> $R/T05_failures.txt; return 0; }; guard $OUT 0.5 || { echo "$n guard failed" >> $R/T05_failures.txt; return 0; }; fi
  $PY/llm4decompile_run.py --model $m --kind $k --out $OUT "$@" && $PY/score.py --cands $OUT --out $R/${n}_scored.jsonl || echo "$n failed (recorded)" >> $R/T05_failures.txt
  $PY/purge_model.py $m   # disk budget
}
run llm4d_end1p3b LLM4Binary/llm4decompile-1.3b-v1.5 end
run llm4d_ref1p3b LLM4Binary/llm4decompile-1.3b-v2 ref --ghidra $R/ghidra_candidates.jsonl

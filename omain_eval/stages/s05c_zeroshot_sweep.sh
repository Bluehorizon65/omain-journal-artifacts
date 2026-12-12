source "$(dirname "$0")/common.sh"
for m in Qwen/Qwen2.5-0.5B-Instruct Qwen/Qwen2.5-1.5B-Instruct Qwen/Qwen2.5-3B-Instruct Qwen/Qwen2.5-Coder-1.5B-Instruct; do
  n=zs_$(basename $m); OUT=$R/${n}_candidates.jsonl
  disk_ok 7 $n $R/T13_failures.txt || continue
  $PY/hf_zeroshot_run.py --model $m --out $OUT && $PY/score.py --cands $OUT --out $R/${n}_scored.jsonl || echo "$n failed" >> $R/T13_failures.txt
  $PY/purge_model.py $m   # disk budget
done
for m in Qwen/Qwen2.5-7B-Instruct Qwen/Qwen2.5-Coder-7B-Instruct; do
  n=zs_$(basename $m)_4bit; OUT=$R/${n}_candidates.jsonl
  disk_ok 16 $n $R/T13_failures.txt || continue
  $PY/hf_zeroshot_run.py --model $m --4bit --out $OUT && $PY/score.py --cands $OUT --out $R/${n}_scored.jsonl || echo "$n failed" >> $R/T13_failures.txt
  $PY/purge_model.py $m   # disk budget
done

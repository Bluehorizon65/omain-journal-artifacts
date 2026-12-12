#!/usr/bin/env bash
# T10: 5 inputs -> the repo's own end-to-end test (test_end_to_end.py: real API job incl. stage-12 packaging,
# unzip, make test, start service/api_server.py, /health /search /ask), then a plain `make` in the extracted package.
# Resumable: inputs already in the csv are skipped. Run from the repo root.
OUT=omain_eval/results/package_smoke.csv; LOG=omain_eval/logs
[ -f $OUT ] || echo "input,build_ok,serve_ok,seconds,e2e_checks_failed,notes" > $OUT
export HF_HUB_OFFLINE=1 UNSLOTH_DISABLE_STATISTICS=1
for b in fibonacci bubble_sort calculator prime_checker string_reverse; do
  grep -q "^$b," $OUT && continue
  t0=$(date +%s)
  ./env/bin/python test_end_to_end.py --binary sample_binaries/$b.exe --base-model $HOME/omain_models/qwen2.5-3b-instruct \
      --no-web --pdf /nonexistent.pdf > $LOG/package_$b.log 2>&1
  t1=$(date +%s); L=$LOG/package_$b.log
  pkg=$(grep -oP '\(package extracted at \K[^)]+' $L)
  build_ok=0; [ -n "$pkg" ] && make -C "$pkg/src" all > $LOG/package_${b}_make.log 2>&1 && build_ok=1
  serve_ok=0; grep -q "✓.*service /health" $L && grep -q "✓.*service /ask" $L && serve_ok=1
  nf=$(grep -oP '^\K[0-9]+(?= CHECK\(S\) FAILED)' $L || echo 0); grep -q "ALL CHECKS PASSED" $L && nf=0
  notes=$(grep -E "✗" $L | sed 's/\x1b\[[0-9;]*m//g; s/,/;/g' | cut -c1-90 | tr '\n' '|' | cut -c1-600)
  echo "$b,$build_ok,$serve_ok,$((t1-t0)),$nf,\"$notes\"" >> $OUT
done
cat $OUT

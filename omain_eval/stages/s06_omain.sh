source "$(dirname "$0")/common.sh"
grep -q NotImplementedError omain_eval/scripts/omain_adapter.py && { echo "omain_adapter.py not wired yet (Phase A)"; exit 1; }
$PY/build_funconly.py bench   # F3 option B (D31): Omain gets target function + empty main only
OUT=$R/omain_candidates.jsonl
if [ ! -s $OUT ]; then $PY/run_omain.py --out $OUT & PID=$!
  for i in $(seq 720); do [ "$(wc -l < $OUT 2>/dev/null || echo 0)" -ge 20 ] && break; kill -0 $PID 2>/dev/null || break; sleep 10; done
  kill $PID 2>/dev/null || true; wait $PID 2>/dev/null || true; guard $OUT 0.5; fi
$PY/run_omain.py --out $OUT
$PY/score.py --cands $OUT --out $R/omain_scored.jsonl

#!/usr/bin/env bash
# Run stages in order, one at a time, resumable. Start with: tmux new-session -d -s ext 'bash omain_eval/ops/chain.sh'
cd "$(dirname "$0")/.."            # omain_eval/
source .venv/bin/activate 2>/dev/null
mkdir -p logs
STAGES=(s02_dataset s02b_extra_data s04_ghidra s05_llm4d_1p3b s05b_llm4d_6p7b s05c_zeroshot_sweep s05d_own9 s06_omain s06b_robustness s07_repair s08_retrieval s08b_retrieval_task s09_training s10_package s11_analyze s12_software_quality)
while true; do
  [ -f ops/STOP ] && { echo "stop file found"; exit 0; }
  [ -f logs/FAILED.txt ] && { echo "a stage failed: $(cat logs/FAILED.txt)"; exit 1; }
  next=""
  for s in "${STAGES[@]}"; do
    [ -f "logs/$s.done" ] || [ -f "logs/$s.stopped" ] || { next=$s; break; }
  done
  if [ -z "$next" ]; then echo "$(date -Is) all stages finished" >> logs/chain.log; touch logs/ALL_DONE; exit 0; fi
  echo "$(date -Is) start $next" >> logs/chain.log
  if bash "stages/$next.sh" >> "logs/$next.log" 2>&1; then
    touch "logs/$next.done"; echo "$(date -Is) done $next" >> logs/chain.log
  else
    echo "$(date -Is) $next failed (see logs/$next.log)" > logs/FAILED.txt
  fi
done

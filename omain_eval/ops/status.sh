#!/usr/bin/env bash
cd "$(dirname "$0")/.."
echo "== stages"; ls logs/*.done logs/*.stopped 2>/dev/null; cat logs/FAILED.txt 2>/dev/null
echo "== chain.log"; tail -5 logs/chain.log
echo "== gpu"; nvidia-smi --query-gpu=utilization.gpu,memory.used,temperature.gpu --format=csv
echo "== progress (rows per result file)"; for f in results/*_candidates.jsonl results/*_scored.jsonl; do [ -f $f ] && echo "$f $(wc -l < $f)"; done
echo "== questions"; tail -5 docs/QUESTIONS.md

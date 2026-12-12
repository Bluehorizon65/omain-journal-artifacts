#!/usr/bin/env bash
# T16D: Omain (default budget) on the 60 fresh AI-written whole programs x O0/O2, scored strict/lenient vs the original's output.
cd "$(dirname "$0")/../.."; source omain_eval/.venv/bin/activate; R=omain_eval/results
BENCH=fresh python omain_eval/scripts/run_omain.py --whole --out $R/omain_fresh_candidates.jsonl
python omain_eval/scripts/score.py --mode ref --meta-dir data/fresh --cands $R/omain_fresh_candidates.jsonl --out $R/omain_fresh_scored.jsonl

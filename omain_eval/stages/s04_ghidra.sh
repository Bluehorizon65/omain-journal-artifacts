source "$(dirname "$0")/common.sh"
$PY/run_ghidra.py --ghidra "$HOME/tools/ghidra" --out $R/ghidra_candidates.jsonl
$PY/score.py --cands $R/ghidra_candidates.jsonl --out $R/ghidra_scored.jsonl

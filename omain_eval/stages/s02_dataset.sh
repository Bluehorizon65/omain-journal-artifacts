source "$(dirname "$0")/common.sh"
[ -f data/bench/index.jsonl ] && [ "$(wc -l < data/bench/index.jsonl)" -gt 100 ] && exit 0
$PY/build_dataset.py

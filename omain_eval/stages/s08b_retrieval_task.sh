source "$(dirname "$0")/common.sh"
for q in ghidra omain; do [ -f $R/${q}_candidates.jsonl ] && $PY/retrieval_task.py --queries $R/${q}_candidates.jsonl --name $q || true; done

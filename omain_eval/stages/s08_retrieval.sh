source "$(dirname "$0")/common.sh"
mkdir -p data/corpus_src
for r in redis/redis sqlite/sqlite curl/curl madler/zlib lua/lua openssl/openssl torvalds/linux; do
  d=data/corpus_src/$(basename $r); [ -d $d ] || git clone -q --depth 1 https://github.com/$r $d || true
done
[ -s data/corpus_functions.jsonl ] || python omain_eval/scripts/extract_functions.py data/corpus_src data/corpus_functions.jsonl
ollama list | grep -q nomic-embed-text || ollama pull nomic-embed-text
$PY/retrieval_bench.py --sizes 1000 10000 50000

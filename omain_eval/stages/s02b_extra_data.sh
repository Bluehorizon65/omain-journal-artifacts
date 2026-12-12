source "$(dirname "$0")/common.sh"
[ -d data/corpus_src/TheAlgorithms_C ] || mkdir -p data/corpus_src
for r in redis/redis sqlite/sqlite curl/curl madler/zlib lua/lua; do d=data/corpus_src/$(basename $r); [ -d $d ] || git clone -q --depth 1 https://github.com/$r $d || true; done
$PY/build_programs.py
$PY/build_instruct_dataset.py

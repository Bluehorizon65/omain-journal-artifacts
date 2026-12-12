#!/usr/bin/env bash
# every 30 min: snapshot results/tables/figures locally; commit+push only if this is a git repo with a remote
cd "$(dirname "$0")/.."; mkdir -p ../omain_backup
while true; do
  tar czf "../omain_backup/results_$(date +%Y%m%d_%H%M).tgz" results tables figures STATUS.md docs 2>/dev/null
  ls -1t ../omain_backup/*.tgz | tail -n +25 | xargs -r rm -f
  # git commit+push only when explicitly enabled (master prompt: commit nothing unless asked)
  if [ "${SAVER_GIT:-0}" = 1 ] && git -C .. rev-parse >/dev/null 2>&1 && git -C .. remote | grep -q .; then
    git -C .. add omain_eval/results/*.csv omain_eval/tables omain_eval/STATUS.md omain_eval/docs 2>/dev/null
    git -C .. commit -qm "saver: $(date -Is)" || true
    git -C .. push -q 2>> logs/saver.log || echo "$(date -Is) push failed" >> logs/saver.log
  fi
  sleep 1800
done

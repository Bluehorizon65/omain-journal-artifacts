set -e
cd "$(dirname "$0")/.."            # omain_eval/
cd ..                              # repo root
PY="python omain_eval/scripts"
R=omain_eval/results
guard() { python omain_eval/ops/guard.py "$1" "${2:-0.7}"; }   # 20-item sanity check
# disk budget (master prompt: keep > 20 GB free). usage: disk_ok <GB the next step needs> <label> <failures file>
disk_ok() { local free=$(df -BG --output=avail / | tail -1 | tr -dc 0-9); if [ $((free - $1)) -ge 20 ]; then return 0; fi
  echo "$2 SKIPPED: needs ~$1 GB, only $free GB free (20 GB floor)" | tee -a "$3"; return 1; }

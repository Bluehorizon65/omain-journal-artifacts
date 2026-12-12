source "$(dirname "$0")/common.sh"
grep -q "fill in" omain_eval/ops/package_cmd.txt && { echo "package_cmd.txt not filled (Phase A)"; exit 1; }
eval "$(cat omain_eval/ops/package_cmd.txt)" | tee $R/package_smoke.log

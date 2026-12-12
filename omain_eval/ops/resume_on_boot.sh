#!/usr/bin/env bash
# OPTIONAL. Only install if you want auto-resume after a reboot:  crontab -e  ->  @reboot $REPO/omain_eval/ops/resume_on_boot.sh >> $REPO/omain_eval/logs/boot.log 2>&1
cd "$(dirname "$0")/../.."
sleep 60; until nvidia-smi >/dev/null 2>&1; do sleep 10; done
[ -f omain_eval/logs/NO_AUTORESUME ] && exit 0
bash omain_eval/ops/start.sh

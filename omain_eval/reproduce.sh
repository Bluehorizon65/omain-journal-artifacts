#!/usr/bin/env bash
set -e
# Full pipeline = the chain. Phase A (adapter wiring, fresh programs) must be done first.
bash omain_eval/ops/start.sh
echo 'chain started in tmux session ext; watch: bash omain_eval/ops/status.sh'

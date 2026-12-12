#!/usr/bin/env bash
# start (or restart after reboot) the whole unattended phase
cd "$(dirname "$0")/.."
for s in ext saver watch; do tmux kill-session -t $s 2>/dev/null; done
tmux new-session -d -s ext   'bash omain_eval/ops/chain.sh'  2>/dev/null || tmux new-session -d -s ext 'bash ops/chain.sh'
tmux new-session -d -s saver 'bash ops/saver.sh' 2>/dev/null
tmux new-session -d -s watch 'bash ops/watchdog.sh' 2>/dev/null
tmux ls

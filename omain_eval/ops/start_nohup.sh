#!/usr/bin/env bash
# Same as start.sh, for machines without tmux (no sudo to install it): detached via setsid+nohup, pids in logs/*.pid.
# Stop: touch omain_eval/ops/STOP (chain exits between stages) or kill the pids in logs/*.pid.
cd "$(dirname "$0")/.."; mkdir -p logs
for s in ext saver watch; do [ -f logs/$s.pid ] && kill $(cat logs/$s.pid) 2>/dev/null; done
setsid nohup bash ops/chain.sh    >> logs/chain_stdout.log 2>&1 < /dev/null & echo $! > logs/ext.pid
setsid nohup bash ops/saver.sh    >> logs/saver.log        2>&1 < /dev/null & echo $! > logs/saver.pid
setsid nohup bash ops/watchdog.sh >> logs/watchdog.log     2>&1 < /dev/null & echo $! > logs/watch.pid
for s in ext saver watch; do echo "$s pid $(cat logs/$s.pid)"; done

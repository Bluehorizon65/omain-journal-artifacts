#!/usr/bin/env bash
# pauses the chain's python jobs if GPU > 83 C or CPU > 90 C; resumes when cool
cd "$(dirname "$0")/.."; paused=0
while true; do
  g=$(nvidia-smi --query-gpu=temperature.gpu --format=csv,noheader 2>/dev/null | head -1)
  c=$(sensors 2>/dev/null | grep -m1 -E "Package id 0|Tctl" | grep -oE '[0-9]+\.[0-9]' | head -1 | cut -d. -f1)
  hot=0; [ "${g:-0}" -gt 83 ] && hot=1; [ "${c:-0}" -gt 90 ] && hot=1
  if [ $hot = 1 ] && [ $paused = 0 ]; then pkill -STOP -f "omain_eval/scripts" ; paused=1; echo "$(date -Is) PAUSED gpu=$g cpu=$c" >> logs/watchdog.log; fi
  if [ $hot = 0 ] && [ $paused = 1 ]; then pkill -CONT -f "omain_eval/scripts"; paused=0; echo "$(date -Is) resumed gpu=$g cpu=$c" >> logs/watchdog.log; fi
  sleep 60
done

#!/usr/bin/env bash
# usage: hw_stress.sh "<python command running ONE short Omain job>"   (run from the repo root, env vars exported)
# For VRAM caps 4,6,8,10,12 GB, two emulation methods (decision Q5):
#   capmem  - torch per-process memory fraction (invisible to the Zero-OOM guard, which reads device free memory)
#   ballast - a second process really occupies (total - cap) GB, so the guard sees the reduced free memory
# Neither reproduces a smaller card's bandwidth/compute. The repo has no switch to disable the guard -> 'off' rows SKIPPED.
CMD="$1"; OUT=omain_eval/results/hwcap.csv; L=omain_eval/logs
echo "cap_gb,method,guard,outcome,seconds,free_mb_seen,peak_mb" > $OUT
TOTAL=$(nvidia-smi --query-gpu=memory.total --format=csv,noheader,nounits | head -1)
outcome() { local rc=$1 log=$2 o=ok; [ $rc -ne 0 ] && o=fail; grep -qi "out of memory" $log && o=OOM
  grep -q '"status": "simulated"' $log && o="simulated (no CUDA: no adapter)"; echo $o; }
for gb in 4 6 8 10 12; do
  for method in capmem ballast; do
    echo "$gb,$method,off,SKIPPED (repo has no switch to disable the Zero-OOM guard),0,NA,NA" >> $OUT
    log=$L/hw_${gb}_${method}.log; free=NA; BPID=
    if [ $method = capmem ]; then
      frac=$(python -c "print(min(1.0,$gb*1024/$TOTAL))")
      c=$(echo "$CMD" | sed "s#^python #python omain_eval/scripts/capmem.py $frac #")
    else
      c="$CMD"; occ=$(python -c "print(max(0.0,($TOTAL-$gb*1024)/1024))")
      coproc BAL { exec python omain_eval/scripts/ballast.py $occ 2>&1; }; BPID=$BAL_PID   # exec: BPID is python itself (D35)
      read -t 300 -r line <&"${BAL[0]}"; free=$(echo "$line" | awk '/^ready/{print $2}')
    fi
    python omain_eval/scripts/monitor_gpu.py $L/hw_${gb}_${method}_gpu.csv & MON=$!
    t0=$(date +%s); timeout 1800 bash -c "$c" > $log 2>&1; rc=$?; t1=$(date +%s)
    kill $MON 2>/dev/null; [ -n "$BPID" ] && { kill $BPID 2>/dev/null; wait $BPID 2>/dev/null; }
    peak=$(awk -F, 'NR>1{if($2>m)m=$2}END{print m+0}' $L/hw_${gb}_${method}_gpu.csv)
    echo "$gb,$method,on,$(outcome $rc $log),$((t1-t0)),${free:-NA},$peak" >> $OUT
  done
done
log=$L/hw_cpu.log; t0=$(date +%s); timeout 3600 bash -c "CUDA_VISIBLE_DEVICES= $CMD" > $log 2>&1; rc=$?; t1=$(date +%s)
echo "0,cpu_only,on,$(outcome $rc $log),$((t1-t0)),NA,NA" >> $OUT
cat $OUT

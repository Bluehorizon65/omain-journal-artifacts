source "$(dirname "$0")/common.sh"
grep -q "fill in" omain_eval/ops/train_cmd.txt && { echo "train_cmd.txt not filled (Phase A)"; exit 1; }
echo "run,seed,seconds,peak_vram_gb,steps,samples,final_loss,train_seconds,trainer_peak_vram_gb,status,guard_notes" > $R/training_runs.csv.tmp
for seed in 1 2 3 4 5; do
  python omain_eval/scripts/monitor_gpu.py $R/gpu_run$seed.csv & MON=$!
  t0=$(date +%s); CMD=$(sed "s/<seed>/$seed/" omain_eval/ops/train_cmd.txt)
  eval "$CMD --seed $seed" > omain_eval/logs/train_seed$seed.log 2>&1 || true
  t1=$(date +%s); kill $MON 2>/dev/null || true
  peak=$(awk -F, 'NR>1{if($2>m)m=$2}END{printf "%.2f", m/1024}' $R/gpu_run$seed.csv)
  # steps/samples/final_loss(=trainer train_loss)/train_seconds/peak/status/guard notes from auto_trainer's JSON result line
  echo "$seed,$seed,$((t1-t0)),$peak,$(python omain_eval/scripts/parse_train_log.py omain_eval/logs/train_seed$seed.log)" >> $R/training_runs.csv.tmp
done
mv $R/training_runs.csv.tmp $R/training_runs.csv

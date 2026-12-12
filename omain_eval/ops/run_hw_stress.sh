#!/usr/bin/env bash
# T14 launcher: short adapter-training job (1 epoch, train_hw20, seed 1234) under hw_stress.sh
cd "$(dirname "$0")/../.."; source omain_eval/.venv/bin/activate
export HF_HUB_OFFLINE=1 UNSLOTH_DISABLE_STATISTICS=1
bash omain_eval/scripts/hw_stress.sh "python omain_eval/scripts/train_seeded.py --seed 1234 --dataset data/train_hw20.jsonl --out omain_eval/work/train_hw --epochs 1 --base-model $HOME/omain_models/qwen2.5-3b-instruct"

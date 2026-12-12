#!/usr/bin/env bash
mkdir -p omain_eval/results/env omain_eval/results/logs omain_eval/figures omain_eval/tables data
echo "== date"; date; echo "== os"; uname -a; cat /etc/os-release | head -3
echo "== cpu/ram"; lscpu | grep -E "Model name|^CPU\(s\)"; free -h
echo "== disk"; df -h . | tail -2
echo "== gpu"; nvidia-smi --query-gpu=name,driver_version,memory.total,memory.used --format=csv 2>&1
echo "== tools"; for t in gcc clang objdump java python3 pip git make ollama nvcc ctags; do printf "%s: " $t; (command -v $t && $t --version 2>&1 | head -1) || echo MISSING; done
echo "== python pkgs"; python3 - <<'PY'
import importlib
for m in ["torch","transformers","bitsandbytes","peft","datasets","unsloth","scipy","numpy","matplotlib","pandas","faiss","sentence_transformers","fastapi","lief","capstone","huggingface_hub"]:
    try:
        mod=importlib.import_module(m); print(m, getattr(mod,"__version__","ok"))
    except Exception as e: print(m,"MISSING",type(e).__name__)
try:
    import torch; print("cuda",torch.cuda.is_available(), torch.version.cuda)
except Exception: pass
PY
echo "== repo"; git log --oneline | head -5 2>/dev/null; ls

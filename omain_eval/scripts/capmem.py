"""Hardware-adaptivity wrapper: cap this process's CUDA memory, then run a script. usage: capmem.py <fraction 0-1> script.py [args]
Combine with CUDA_VISIBLE_DEVICES="" for CPU-only. Result (exit code, time, OOM or not) is recorded by hw_stress.sh"""
import sys, runpy, torch
frac = float(sys.argv[1]); sys.argv = sys.argv[2:]
torch.cuda.set_per_process_memory_fraction(frac)
runpy.run_path(sys.argv[0], run_name="__main__")

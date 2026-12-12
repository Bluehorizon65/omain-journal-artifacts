"""T14 ballast: really occupy <GB> of GPU memory in a separate process so Omain's Zero-OOM guard (which reads device
free memory via torch.cuda.mem_get_info) sees a smaller card. Prints 'ready <free_mb>' then holds until killed.
Neither this nor capmem.py reproduces a smaller card's bandwidth or compute. usage: ballast.py <GB>"""
import sys, time, torch
gb = float(sys.argv[1])
hold = torch.empty(int(gb * 2**30), dtype=torch.uint8, device="cuda") if gb > 0 else None
torch.cuda.synchronize()
free, _ = torch.cuda.mem_get_info()
print(f"ready {free // 2**20}", flush=True)
while True:
    time.sleep(60)

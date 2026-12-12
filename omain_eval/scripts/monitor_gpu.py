import subprocess, sys, time
out = sys.argv[1]
with open(out, "w") as f:
    f.write("t,mem_mb,util,power_w,temp_c\n"); t0 = time.time()
    while True:
        r = subprocess.run(["nvidia-smi", "--query-gpu=memory.used,utilization.gpu,power.draw,temperature.gpu", "--format=csv,noheader,nounits"], capture_output=True, text=True).stdout.strip()
        f.write(f"{time.time()-t0:.1f},{r.replace(' ','')}\n"); f.flush(); time.sleep(1)

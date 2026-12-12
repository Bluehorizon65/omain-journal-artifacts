"""Prints one csv tail from auto_trainer's JSON 'result' event: steps,samples,final_loss,train_seconds,trainer_peak_vram_gb,status,guard_notes"""
import sys, json
res = {}
for line in open(sys.argv[1], errors="replace"):
    if line.startswith("{"):
        try:
            e = json.loads(line)
        except ValueError:
            continue
        if e.get("event") == "result": res = e["result"]
        if e.get("event") == "error": res = {"status": "error: " + e.get("message", "")[:80]}
g = ";".join(res.get("profile", {}).get("guard_notes", [])).replace(",", " ").replace('"', "'")
print(",".join(str(res.get(k, "NA")) for k in ("steps_trained", "dataset_samples", "train_loss", "train_seconds", "peak_vram_gb", "status")) + f',"{g}"')

"""Generic LLM baseline / model-size sweep: any instruct model decompiles asm -> C zero-shot (no compiler loop).
Use for Qwen2.5 0.5B/1.5B/3B (Omain's base family) and 7B in 4-bit. Same prompt for all models."""
import argparse, time, torch
from transformers import AutoTokenizer, AutoModelForCausalLM, BitsAndBytesConfig
from common import ROOT, read_jsonl, append, done_ids, seed_all, BENCH_DIR
ap = argparse.ArgumentParser(); ap.add_argument("--model", required=True); ap.add_argument("--out", required=True)
ap.add_argument("--4bit", dest="q4", action="store_true"); ap.add_argument("--limit", type=int, default=0)
a = ap.parse_args(); seed_all()
tok = AutoTokenizer.from_pretrained(a.model)
kw = dict(torch_dtype=torch.bfloat16, device_map="cuda")
if a.q4: kw["quantization_config"] = BitsAndBytesConfig(load_in_4bit=True, bnb_4bit_quant_type="nf4", bnb_4bit_compute_dtype=torch.bfloat16)
model = AutoModelForCausalLM.from_pretrained(a.model, **kw).eval(); name = a.model.split("/")[-1] + ("-4bit" if a.q4 else "") + "-zeroshot"
seen = done_ids(a.out); n = 0
SYS = "You are a decompiler. Convert the x86-64 assembly of one function into compilable C source code. Output only the C function."
for r in read_jsonl(BENCH_DIR / "index.jsonl"):
    if r["id"] in seen: continue
    if a.limit and n >= a.limit: break
    asm = open(f'{r["dir"]}/asm.txt').read()
    msgs = [{"role": "system", "content": SYS}, {"role": "user", "content": asm}]
    ids = tok.apply_chat_template(msgs, add_generation_prompt=True, return_tensors="pt", return_dict=True).to("cuda")
    torch.cuda.reset_peak_memory_stats(); t0 = time.time()
    with torch.no_grad(): out = model.generate(**ids, max_new_tokens=512, do_sample=False)
    code = tok.decode(out[0][ids["input_ids"].shape[1]:], skip_special_tokens=True)
    append(a.out, dict(id=r["id"], method=name, code=code, seconds=time.time() - t0, peak_vram_mb=torch.cuda.max_memory_allocated() / 2**20)); n += 1

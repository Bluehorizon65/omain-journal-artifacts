"""Two model families (verified from the LLM4Decompile README):
  End  (v1.5): input = objdump asm of the function.          models: llm4decompile-1.3b-v1.5, 6.7b-v1.5
  Ref  (v2)  : input = GHIDRA pseudo-code (refines it).      models: llm4decompile-1.3b-v2, 6.7b-v2 (9b/22b too big for 12 GB even in 4-bit? try 9b 4-bit)
Prompts, checked against the LLM4Decompile repo @85b364bf (see docs/design_decisions.md):
  End: evaluation/run_evaluation_llm4decompile.py -> '# This is the assembly code with {OPT} optimization:\n' + asm + '\n# What is the source code?\n'
       asm = our objdump of the function, address column and '#' comments removed (README quick-start cleaning).
  Ref: ghidra/demo.py -> '# This is the assembly code:\n' + ghidra_pseudo.strip() + '\n# What is the source code?\n'
  max_new_tokens=512 = the eval script's default; greedy decoding."""
import argparse, time, torch
from transformers import PreTrainedTokenizerFast, AutoModelForCausalLM, BitsAndBytesConfig
from common import ROOT, read_jsonl, append, done_ids, seed_all, BENCH_DIR
ap = argparse.ArgumentParser(); ap.add_argument("--model", required=True); ap.add_argument("--out", required=True)
ap.add_argument("--kind", choices=["end", "ref"], required=True); ap.add_argument("--ghidra", help="ghidra candidates jsonl (for ref)")
ap.add_argument("--4bit", dest="q4", action="store_true"); ap.add_argument("--limit", type=int, default=0)
a = ap.parse_args(); seed_all()
gh = {r["id"]: r["code"] for r in read_jsonl(a.ghidra)} if a.ghidra else {}
# F2: transformers 5 maps these repos to a slow LlamaTokenizer that drops spaces/newlines; load tokenizer.json directly.
tok = PreTrainedTokenizerFast.from_pretrained(a.model)
_rt = "# This is the assembly code:\nmov  %rsp,%rbp\n"
assert tok.decode(tok(_rt).input_ids, skip_special_tokens=True) == _rt, "tokenizer round-trip failed"
kw = dict(torch_dtype=torch.bfloat16, device_map="cuda")
if a.q4: kw["quantization_config"] = BitsAndBytesConfig(load_in_4bit=True, bnb_4bit_quant_type="nf4", bnb_4bit_compute_dtype=torch.bfloat16)
model = AutoModelForCausalLM.from_pretrained(a.model, **kw).eval()
name = a.model.split("/")[-1] + ("-4bit" if a.q4 else ""); seen = done_ids(a.out); n = 0
for r in read_jsonl(BENCH_DIR / "index.jsonl"):
    if r["id"] in seen: continue
    if a.limit and n >= a.limit: break
    inp = open(f'{r["dir"]}/asm.txt').read() if a.kind == "end" else gh.get(r["id"], "")
    if not inp.strip(): append(a.out, dict(id=r["id"], method=name, code="", skipped="no input")); continue
    if a.kind == "end":
        inp = "\n".join(l.split("\t", 1)[-1].split("#")[0].strip() for l in inp.splitlines()).strip()
        prompt = f"# This is the assembly code with {r['opt']} optimization:\n" + inp + "\n# What is the source code?\n"
    else:
        prompt = "# This is the assembly code:\n" + inp.strip() + "\n# What is the source code?\n"
    ids = tok(prompt, return_tensors="pt", truncation=True, max_length=3072).to("cuda")
    torch.cuda.reset_peak_memory_stats(); t0 = time.time()
    with torch.no_grad(): out = model.generate(**ids, max_new_tokens=512, do_sample=False)
    code = tok.decode(out[0][len(ids.input_ids[0]):], skip_special_tokens=True)
    append(a.out, dict(id=r["id"], method=name, code=code, seconds=time.time() - t0, peak_vram_mb=torch.cuda.max_memory_allocated() / 2**20)); n += 1

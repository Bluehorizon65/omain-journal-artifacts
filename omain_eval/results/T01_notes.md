# T01 Recon notes (2026-12-07)

Raw machine/tool listing: `results/env/env_report.txt`.

## Machine
- CPU Intel Core i7-14700, RAM 15 GiB, GPU NVIDIA GeForce RTX 4070 12282 MiB, driver 595.112.07, Ubuntu 24.04, kernel 6.8.0-151.
- Disk: 37 GB free on / at the end of Phase A (floor is 20 GB). Model downloads must be deleted after use (see design_decisions.md D7).
- No sudo. Missing: `tmux`, `screen`, `sensors` (lm-sensors), `nvcc`, `ctags`. Present: gcc 13.3.0, clang 18.1.3, objdump 2.42, java 17 (system), ollama 0.31.1.
- `python3` on PATH is an unrelated venv (`~/Documents/tripsnap/venv`). It must not be used: Omain runs from `./env` (a symlink to `~/Desktop/project_new/finalyear/env`, Python 3.12.3), the pack runs from `omain_eval/.venv`.
- Network: github.com and huggingface.co reachable; occasional TLS "connection reset" (curl retries fix it). The local HF cache was wiped earlier (only 328 MB left).

## Omain (repo at commit efffb7c + untracked omain_eval/)
- Entry point: `backend/main.py` (FastAPI). `POST /api/pipeline/run` launches a 12-stage job (`backend/orchestrator.py`).
- Phase 1, stages 1-4 (what the benchmark exercises):
  1. `NativeBinaryAnalyzer(binary).analyze(ws, name)`: ELF/objdump, user functions vs CRT. Stripped binaries give "no user functions" and the job is rejected.
  2. `PipelineClient.run_pipeline`: CFG-structured pseudo-C. The 11 microservices are opt-in (`OMAIN_DECOMPILER_SERVICES=1`); default is the native standalone path, which is what runs here.
  3. `SemanticAnalyzer` (Ollama, default `qwen2.5-coder:7b`): `propose_test_inputs`, `capture_reference_outputs` (runs the original binary), `lift_to_c`.
  4. `CompilerVerifier(agent, attempts, drafts).verify_and_reflect(...)`: gates compile -> string provenance -> stdout equivalence -> warnings. C: 7 attempts, 3 drafts, re-lift at temperature 0.3+0.2n; if behaviour still differs, an escalation round (fresh lift at T=0.5, 7 attempts, 2 drafts); keep the round matching more cases.
- **Omain works only on whole executables**, not on a single function. The adapter runs it on the benchmark binary (function + test main) and hands the scorer Omain's C minus `main()`.
- Repair loop: the same `verify_and_reflect` with compiler diagnostics fed back to the LLM ("reflection repair").
- Training: `python -m phase2_engine.auto_trainer --dataset --out --use-case --epochs --base-model` (Unsloth QLoRA, r=16). Emits JSON lines (`profile`, `sizing`, `step`, `eval`, `result`). The result has `steps_trained`, `dataset_samples`, `train_loss`, `train_seconds`, `peak_vram_gb`, `profile.guard_notes`. **No `--seed`** (hard-coded 3407), so the wrapper is `scripts/train_seeded.py`.
- Zero-OOM guard (`profile_hardware` + `unload_ollama_models`): unloads Ollama models; tier by total VRAM; halves batch/seq if free < 75 % of total; drops to 3B/1.5B registries if free < 7 / 4.5 GB. **No switch exists to disable it** (no flag, no env var).
- Packaging: no standalone CLI. `SoftwarePackager.assemble_package` runs as stage 12 of a full job. The repo's own end-to-end test `test_end_to_end.py` drives a real job through the API, unzips the package, runs `make test`, starts `service/api_server.py`, and calls `/health`, `/search`, `/ask`.
- Local base model for training: `~/omain_models/qwen2.5-3b-instruct` (bf16 safetensors converted earlier from Ollama's qwen2.5:3b GGUF). Needs `HF_HUB_OFFLINE=1 UNSLOTH_DISABLE_STATISTICS=1` (Unsloth's statistics call hangs offline).

## Where the paper's evaluation set lives (`reviewer_package/`)
- 9 programs / 18 runs: `sample_binaries/*.exe` (fibonacci, bubble_sort, calculator, prime_checker, string_reverse, plain + `_O0`) and `reviewer_package/extension/{src,bin}` (gcd, run_count, palindrome, bit_count, minmax at -O0/-O2).
- `verify.py` (284 fixture checks), `verify_lifts.py` (18 candidate comparisons), `cases.json`, `SHA256SUMS`.
- `runs/grade/`: the archived training run (job_70349842): 95 samples, 36 steps, 3 epochs, 73.0 s, 7.13 GB, local Qwen2.5-3B, Tier 2 (bs 2, ga 4). Its `training_dataset.jsonl` is byte-identical to `workspace/job_70349842/training_dataset.jsonl`.

## Logs and metrics
- Job state: `workspace/job_*/job_state.json`, `events.json`, `training.log`. Phase B logs: `omain_eval/logs/`.

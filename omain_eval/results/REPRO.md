# Reproducing the results

## Hardware and software (measured, results/env/)
- Intel Core i7-14700 (28 threads), 15 GB RAM, no swap; NVIDIA RTX 4070 12 GB, driver 595.112.07; Ubuntu 24.04.4, kernel 6.8.0-151.
- gcc 13.3.0, clang 18.1.3, GNU objdump 2.42, Ghidra 12.2 with Temurin JDK 25.0.5.1, Ollama 0.31.1, Python 3.12.3.
- Key Python packages: torch 2.14.1 (CUDA 13.0 build), transformers 5.17.0, unsloth 2026.11.13, bitsandbytes 0.50.2, peft 0.22.0, trl 1.15.0, numpy 2.5.0, pandas 2.2.2. Full list: results/env/pip_freeze.txt (160 packages).
- Omain repository commit: efffb7cb87384806d5d8838696f5be7179c4f0c0 (source not modified; wrappers in omain_eval/scripts/).
- Models and revisions: results/MODELS.md. Downloads with SHA256 and commits: results/env/downloads.md.

## Commands (from the repository root)
```bash
bash omain_eval/ops/start_nohup.sh          # runs ops/chain.sh: all stages below in order, resumable, logs in omain_eval/logs/
bash omain_eval/ops/run_hw_stress.sh        # T14 hardware adaptivity (results/hwcap.csv)
bash omain_eval/ops/run_fresh.sh            # T16D Omain on the 120 fresh whole programs
python omain_eval/scripts/retrieval_task.py --queries omain_eval/results/ghidra_candidates.jsonl --name ghidra   # T17 Ghidra queries (D36)
python omain_eval/scripts/analyze.py && python omain_eval/scripts/analyze2.py   # tables/ and figures/
```
Frozen settings: seed 1234, 10 s execution limit (plus 2 GB address space, 10 s CPU, 16 MB output per program), candidates compiled with gcc -O0 -w -lm, greedy decoding with 512 new tokens for all generative baselines.

## Stage runtimes (valid runs, from logs/chain.log)
| Stage | What | Wall time |
|---|---|---|
| s02 / s02b | build benchmark (653) / extra data | < 1 min / 1 min 42 s |
| s04 | Ghidra on 653 | 48 min |
| s05 | LLM4Decompile 1.3B End + Ref (re-run after D29) | 49 min |
| s05b | LLM4Decompile 6.7B End + Ref, 4-bit (re-run) | 1 h 21 min |
| s05c | zero-shot Qwen sweep (6 models) | 3 h 52 min |
| s05d | own9 case study | 1 min |
| s06 | Omain on 653, function-only binaries (D31) | about 6 h 14 min (two parts: OOM stop at 274, D32) |
| s06b | clang + stripped builds, Ghidra and Omain on subset164 | 2 h 3 min |
| s07 | Omain 0-3 attempts on subset164; Omain repair of Ghidra and LLM4D-End-1.3B failures | 4 h 16 min |
| s08 / s08b | retrieval scale / retrieval task (Omain queries) | 19 min / 15 min |
| s09 | 5 seeded adapter training runs | 8 min |
| s10 | package smoke (5 programs) | 13 min |
| s11 / s12 | analysis / software quality | < 1 min each |
| T14 | hardware stress (10 GPU runs + CPU) | about 7 min |

Median seconds per sample (tables/frontier.csv): Ghidra 4.3, LLM4D-End-1.3B 1.2, LLM4D-Ref-6.7B 2.0, Omain 17.7.

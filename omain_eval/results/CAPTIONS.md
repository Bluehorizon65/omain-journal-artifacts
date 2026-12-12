# Captions (one factual caption per figure and table)

## Figures (omain_eval/figures/, PNG 300 dpi and PDF)
- **F1_passrate.** Strict re-executability on HumanEval-Decompile (N = 653): share of samples whose benchmark test program exits 0 with the method's output linked in. Bars show the overall rate with 95% Wilson intervals; labels give passed/total. Red bars involve Omain; "+omain_repair" = the baseline's output followed by Omain's compile-and-repair loop (max 3 attempts) on its failing samples.
- **F5_recall.** Recall@10 of approximate search relative to exact float32 search, 1,000 queries over 1k, 10k and 50k C-function embeddings (nomic-embed-text, 768-d): float32 versus per-dimension 4-bit scalar quantization.
- **F6_latency.** Median query latency (microseconds, log scale) of the same searches; the 4-bit search is a NumPy reference implementation.
- **F7_training.** Peak GPU memory (nvidia-smi, GB) of five seeded QLoRA adapter-training runs of Qwen2.5-3B on an RTX 4070 (12 GB).
- **F8a_frontier_vram / F8b_frontier_time.** Pass rate on HumanEval-Decompile versus median peak VRAM per sample (a) and median seconds per sample (b) for each method. Ghidra runs on the CPU (VRAM 0).
- **F9_failure_taxonomy.** Outcome of every sample per method: pass, assertion failure (wrong result), compile error, crash, timeout.
- **F10_robustness.** Pass rate on the 164-sample subset for gcc builds (default), clang builds and stripped binaries, for Ghidra and Omain.
- **F11_secondary_metrics.** Mean similarity of each method's output to the original source: token edit similarity, cyclomatic-complexity ratio and identifier-set Jaccard overlap.
- **F12_hw_adaptivity.** Peak device memory of a short adapter-training run under emulated VRAM caps of 4-12 GB (per-process cap). All runs completed (labels); the dashed line is the cap.
- **F13_retrieval_task_omain / F13_retrieval_task_ghidra.** Binary-to-source retrieval: Hit@10 for finding a function's original source among 1k-50k distractor functions, using Omain's or Ghidra's output as the query (300 queries, the same samples for both), for float32 and 8/4/2-bit quantization schemes.
- **F14_training_traces.** GPU memory and power over time for the five training runs.
- **F2_app.** The Omain desktop application (web build) on one complete run of the grade-analyzer program: (a) start screen with the executable and options; (b) verification: C needed 7 repair attempts, C++ and Python 1 each, all three compile and reproduce the original's output on the recorded inputs; (c) adapter training under the memory guard: 42 steps in 181.3 s, peak VRAM 8.13 GB on the 12 GB RTX 4070. The whole run, through packaging, took 570 s.

## Tables (omain_eval/tables/, CSV and LaTeX)
- **main_passrate.** Passed samples, rate and 95% Wilson interval per method and optimisation level (O0-O3, ALL), N = 653 (O0 164, O1-O3 163 each); "compiled" = share of outputs that compiled with the test harness.
- **mcnemar.** Paired comparison of Omain with every other method on the same samples (only_a = passed by Omain only, only_b = passed by the other method only, exact binomial p), plus each baseline versus the same baseline followed by Omain's repair loop.
- **repair_ablation.** Omain's repair loop applied to the failing outputs of Ghidra and LLM4Decompile-End-1.3B: baseline passes, outputs repaired, newly passing, combined pass rate.
- **attempt_budget.** Omain with 0, 1, 2 and 3 repair attempts on the 164-sample subset, and Omain's default run restricted to the same samples.
- **robustness.** Pass rate of Ghidra and Omain on the 164-sample subset with gcc (default), clang and stripped builds.
- **failure_taxonomy.** Share of each outcome category per method.
- **frontier.** Pass rate, median peak VRAM and median seconds per sample per method.
- **secondary_metrics.** Mean edit similarity, length ratio, complexity ratio and identifier overlap with the original source per method.
- **retrieval.** Recall@10, p50/p95 latency, index bytes and build time for float32 and 4-bit search at 1k/10k/50k vectors.
- **retrieval_task_omain / retrieval_task_ghidra.** Hit@1, Hit@10 and MRR of binary-to-source retrieval per index size and quantization scheme.
- **training_summary / energy.** Summary statistics of the five training runs; energy per run (Wh, integral of GPU power).
- **hwcap.** Outcome, time and peak memory of the short training run per VRAM cap and emulation method; guard-off rows SKIPPED (no switch), CPU-only row = the trainer's simulated mode.
- **fresh_wholeprogram.** Omain's whole-program reconstruction of 60 new C programs written for this study (O0 and O2, 120 binaries), scored against the original binary's stdout, stderr and exit code: strict and lenient matches, compiled outputs, and Omain's own verification flag compared with the scorer.
- **own9 (results/own9_summary.json, to be typeset).** Case study on the paper's three original programs: archived C/C++/Python reconstructions (18 runs) and fresh Omain C lifts (6 runs), strict (stdout, stderr, exit code) and lenient (stderr ignored) matches.

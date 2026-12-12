# Threats to validity

## Benchmark and contamination
- HumanEval-Decompile is public and small (164 functions, toy-sized). Its sources are likely in the training data of every LLM used; LLM4Decompile was trained for this exact benchmark. This favours the LLM baselines and is why they score high.
- Benchmark functions are compiled with their test harness by the benchmark; Omain was given a function-only binary (D31) so that every method sees only the target function. Omain therefore cannot see how the function is called, which hurts its signature recovery (227/653 compile errors are "too many arguments"); with the whole binary it had an unfair view of the test code (first run, discarded, results/invalid_2026-12-09/).
- The function-only binaries print nothing, so Omain's behaviour check has no signal on this benchmark (claim 6). The benchmark therefore tests Omain outside its intended use (whole programs with observable output). The fresh set and own9 test the intended use, but own9 is tiny (3 programs, 6 runs) and the fresh programs were written by an AI assistant (Claude) for this study.

## Comparison fairness
- The 6.7B LLM4Decompile models and 7B zero-shot models ran in 4-bit NF4 to fit 12 GB; their published fp16 results may be higher.
- Same samples, same 10 s limit, same compiler flags (gcc -O0 for candidates), same scorer, same seed 1234 for all methods. Omain uses its own default prompts, model (qwen2.5-coder:7b via Ollama, Q4_K_M) and attempt budget; it was not tuned on this benchmark.
- Stripped binaries: both Ghidra and Omain fail (1/164 each) because the target function is located by name.
- No baseline was run on the fresh whole programs (the baselines are function-level).

## Nondeterminism and measurement
- LLM outputs: baselines use greedy decoding; Omain's Ollama sampling is its default. Each configuration ran once (no repeated runs except the 5 training seeds), so no run-to-run variance is reported for pass rates.
- Some generated programs have undefined behaviour and flip between crash/pass across executions (e.g. zs_Qwen2.5-1.5B 0050_O1, checked 3x with two scorer versions, D28). Effect on totals: a few samples per method.
- Hardware: one machine (i7-14700, 15 GB RAM, no swap, RTX 4070 12 GB). Several runs hit the 15 GB RAM limit; the kernel killed runaway programs and once Ollama (D32, D33); affected samples were recorded as failures or retried by Omain's client, none were dropped.
- Hardware adaptivity was emulated (per-process cap; ballast process). Neither reproduces a smaller GPU's bandwidth or compute. Runs with the memory guard disabled could not be made (no switch). The CPU-only path ran in the trainer's simulated mode.
- Retrieval latency: the 4-bit search is a NumPy reference implementation (dequantise then dot product), slower than float32 brute force; it shows memory and recall, not speed.

## Changes made during the run (all in docs/design_decisions.md)
- D28 scorer captures program output via files (OOM fix); verdicts unchanged except run-to-run flips.
- D29 LLM4Decompile tokenizer fix: the first four LLM4Decompile runs were invalid and were re-run.
- D31 Omain input changed to function-only binaries (after a first full run on whole benchmark binaries, discarded).
- D32/D33 memory limits for Omain jobs. D34 analysis input handling. D35 hardware-test ballast cleanup (first T14 run discarded). D36 embedding context truncation (4 Ghidra queries).

## What is NOT claimed
- That Omain alone is a better decompiler than Ghidra or LLM4Decompile (it is not, on this benchmark).
- That more repair attempts raise Omain's own pass rate (0-3 attempts: 9/10/9/10 of 164).
- That the trained adapter improves anything (not evaluated).
- Any result on stripped binaries, other architectures, Windows binaries, or C++ beyond the own9 case study.

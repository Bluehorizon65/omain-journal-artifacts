# Datasets

## bench: HumanEval-Decompile (T02)
- Source: LLM4Decompile `legacy-test/decompile-eval-executable-gcc-obj.json` at commit 85b364bf (see env/downloads.md). 164 functions x O0-O3 = 656 rows.
- Rebuilt locally with gcc 13.3.0 (`gcc -O{0..3} -lm`), disassembled with `objdump -d --no-show-raw-insn`.
- N = 653 indexed (O0 164, O1 163, O2 163, O3 163). Excluded 3: task 79 at O1/O2/O3 (`orig_test_fail`: the original aborts with "*** buffer overflow detected ***" under Ubuntu's default `_FORTIFY_SOURCE` at -O1 and above). List: `T02_bench_excluded.txt`. Log: `logs/s02_dataset_phaseA.log`.
- Phase A test subsets (symlinks into bench, used only for smoke tests): `data/bench_smoke` (first 5), `data/bench_dry20` (first 20), `data/bench_one` (1).
- Threat to validity: HumanEval is public and in many training corpora; LLM4Decompile was trained for this exact benchmark.

## fresh: 60 new C programs (T16D)
- **Provenance: all 60 programs in `data/fresh_src/` were written by an AI assistant (Claude, in this Claude Code session, 2026-12-07)** for this study. They were not copied from any repository. They cannot be in the training data of models released before that date.
- Constraints: deterministic, no input, print results, 30-62 lines each, no `scanf/gets/fgets/getchar/time()/rand()`, no local includes.
- Topics: string handling (f01-f10), numeric (f11-f20), sorting/searching (f21-f30), structs (f31-f38), recursion (f39-f46), bit tricks (f47-f53), state machines/simulation (f54-f60).
- Checks done before use: each built with `-O1 -fsanitize=undefined,address` and run (no sanitizer report, exit 0) and built with `-O2 -Wall -Wextra` with 0 warnings. Two harmless warnings were fixed (f38 uninitialised-looking variable, f54 array index the compiler could not bound).
- Built with `scripts/build_programs.py --src data/fresh_src --name fresh`: 120 indexed (60 x O0/O2), 0 excluded (`T02b_fresh_excluded.txt`).

## train_hw20 (T14 only)
- `data/train_hw20.jsonl`: the first 20 records of `reviewer_package/runs/grade/training_dataset.jsonl`, for the short hardware-adaptivity training job.

## subset164 (Q4 / D19)
- `data/subset164.txt` (SHA256 066162a90e07a5b6f1fc392d89716fa5c7fdc90c7bdfd0a98cfacab56a64abb5): one sample per task, 41 per O-level, seed 1234, written once by `scripts/make_subset.py`. Used for the 0-3 attempt sweep, clang and stripped runs.

## bench_clang, bench_stripped (T16 robustness)
- Same 164 HumanEval-Decompile functions rebuilt with clang 18.1.3 (656 indexed; task 79 does not abort under clang) and with gcc then `strip` (653). Evaluated on subset164 only.

## Function-only binaries (D31)
- For Omain, each sample also has `funconly_bin` = the target function + `int main(void){return 0;}`, same compiler / -O level / stripping, so Omain sees no benchmark test code (other methods also see only the function).

## own9 (T02 step 3, case study, D24)
- The paper's 3 original programs (grade analyzer, calculator, fibonacci) with the 6 input runs of `reviewer_package/verify_lifts.py` (grade 4, calculator 1, fibonacci 1). Reference = the original binary's stdout, stderr and exit code. Archived reconstructions: 9 (C, C++, Python per program) = 18 runs; fresh Omain C lifts: 3 = 6 runs.

## programs (T02b, TheAlgorithms/C)
- 155 programs indexed (`data/programs`, build log in `logs/s02b_extra_data.log`, exclusions in `T02b_programs_excluded.txt`). Built but NOT evaluated in this study (no time before the submission deadline).

## Retrieval corpus (T08 / T17)
- C functions extracted from curl, linux, lua, openssl, redis, sqlite, TheAlgorithms/C, zlib (commits in env/downloads.md); 724,743 functions extracted, the first 51,000 used (50,000 index + 1,000 queries for T08; up to 50,000 distractors for T17). Embeddings: Ollama nomic-embed-text (768-d).
- T17 queries: the first 300 benchmark samples with non-empty output (the same 300 ids for Ghidra and Omain); target = the sample's original source.

## Fresh set result (T16D)
- Omain (whole-program mode, default budget, 6 GB memory box) on all 120 fresh binaries, scored against the original's output: 12/120 strict, 12/120 lenient, 105/120 compiled; 2 runs stopped by the memory box (recorded as failures). `tables/fresh_wholeprogram.csv`. 7 programs were re-run after an interim 3 GB box (D33 amendments); the 3 GB rows are kept in `work/`.

## Training data (T09)
- `reviewer_package/runs/grade/training_dataset.jsonl`: Omain-generated instruction records from the grade-analyzer run; the trainer used 95 records (36 steps over 3 epochs). Five runs with seeds 1-5 (`results/training_runs.csv`). No held-out evaluation of the adapter was run (CLAIMS_MAP #15: NOT TESTED).

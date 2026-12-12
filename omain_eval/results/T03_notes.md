# T03 Scorer notes

Scorer: `scripts/score.py` (unchanged). Self-test: `scripts/selftest_scorer.py` -> `results/T03_selftest.json`, log `logs/T03_selftest.log`.

- assert mode: PRELUDE (headers + Ghidra typedefs) + candidate + the benchmark's test main, `gcc -O0 -w ... -lm`, run with rlimits (CPU 10 s, AS 2 GB, FSIZE 16 MB, NPROC 64) and a 10 s wall timeout. Pass = exit code 0. Categories: pass, compile_error, assert_fail (rc -6), crash, timeout, wrong_exit.
- ref mode: whole program; strict pass = stdout AND stderr AND exit code equal the reference; `lenient` = stdout and exit code equal (stderr ignored). Both are written per row.

Self-test result (seed 1234, 20 random samples of data/bench, N=653):
- original source as candidate: 20/20 pass
- broken candidate (syntax error): 20/20 fail (compile_error)
- broken candidate (original + constructor that aborts): 20/20 fail
- ref mode: identical program strict+lenient pass; stderr-only difference strict fail / lenient pass; stdout difference fails both.
- SELFTEST: PASS

# Omain journal replication materials

This supplement accompanies *Omain: A Unified Framework for Compiler-Guided Binary Decompilation and Hardware-Adaptive Neural Code Analysis*. The project snapshot used for the archived binaries, native analyzer and plotting script is `e8c72bdc128b03004a80e013ae3dda98d6044a39`. SHA256SUMS identifies every file in the supplement. The two replay reports are new observations.

## Which files support each claim?

| Manuscript result | Evidence and scope |
|---|---|
| Table 2, representation footprint | The plotting script in tools contains the five original aggregate rows. Original counting rules and per-function measurement files could not be recovered. |
| Table 3, token footprint | Published summaries only. Tokenizer revision and token-level observations are unavailable. |
| Table 4, five-program acceptance | originals/ contains two executable variants of each named program. The historical table does not identify a variant by hash. runs/fibonacci and runs/calculator contain saved C, C++ and Python candidates and their one-attempt acceptance reports. These files establish partial provenance. The historical verification logs for the other three rows were not identified. |
| Table 5, retrieval | The 1k/10k/50k fragment lists, queries, baseline runs and per-query timings were not identified. |
| Tables 6–7, throughput and VRAM | runs/grade documents one separate RTX 4070 run with a local Qwen2.5-3B-Instruct model. Historical per-trial logs for the tabulated hardware/model comparisons were not identified. |
| Table 8, Juliet | The paper names CWE-121, CWE-190 and CWE-416. Exact case IDs, suite revision, split, predictions and confusion counts were not identified. The public suite alone cannot reproduce this table. [NIST SARD](https://samate.nist.gov/SARD/) |

## Executables and generated datasets

All ten files in originals/ are Linux x86-64 ELF executables with an .exe suffix. Five carry an _O0 filename. The original C sources, exact flags and historical build commands for those ten files were not located. The saved candidate sources are decompiler outputs.

| Folder | Input linkage and provenance | Dataset |
|---|---|---|
| runs/fibonacci | job_01ad7a51/input_binary.exe matches originals/fibonacci.exe byte for byte | Two saved instruction records |
| runs/calculator | job_ae62f34e/input_binary.exe matches originals/calculator_O0.exe byte for byte | Two saved instruction records |
| runs/grade | job_70349842/input/grade_analyzer matches the bundled grade_analyzer binary. grade_analyzer.c is the demo source, lifted.c and the CPP/Python files are generated outputs. grading_policy.pdf is the demo knowledge input. | training_dataset.jsonl is the saved 95-record training file. validation_report.json records 97 candidates, two removals, and 51 grounded, six code and 38 knowledge records. training_report.json records the configuration, 36 steps and training observations. |

Each JSONL line contains an instruction, input and generated target output. The grade records carry a source category. The two smaller files carry source_binary and language fields. These are generated examples with possible errors. There is no established held-out split for this deposit. The grade reports replace local filesystem prefixes with markers. Sources, dataset rows and binaries are preserved as recovered. The package contains selected traceable runs and omits model weights.

## Replay

Use Linux x86-64 with glibc, GCC/G++, GNU binutils, coreutils and Python 3.10 or later. From this directory run:

```sh
sha256sum -c SHA256SUMS
python3 verify.py > /tmp/omain-fixtures.json
python3 verify_lifts.py > /tmp/omain-lifts.json
```

verify.py runs Omain's native analyzer on each binary, checks that it recovered main, then compares stdout, stderr and exit code against cases.json. Each case contains stdin, expected stdout and expected exit status. replay.json records 26 passing executions (ten archived binaries with fixed inputs and 16 cases across four extension builds). The sorted-array output includes a trailing space. The original programs use built-in examples.

verify_lifts.py compiles the archived C and C++ candidates, parses Python, then executes each candidate and its matched original with identical stdin. lift_replay.json preserves both observations and the comparison, including mismatches. Eight of 18 comparisons agreed on stdout, stderr and exit code. The six Calculator/Fibonacci candidates all differed from their original. Grade Analyzer agreed on eight of twelve comparisons. These cases measure observable behavior for those inputs only. GCC 13 accepted the saved C with warnings. Later toolchains may reject the undeclared glibc scanf symbol in the grade lift.

## Extension programs

gcd exercises Euclidean division, zero operands and invalid input. run_count counts adjacent character runs and covers empty input, repeated characters, transitions and a final line without a newline. Both were added for this deposit. Rebuild the four binaries on Linux from the supplement root:

```sh
for name in gcd run_count; do
  for opt in O0 O2; do
    gcc -std=c99 -Wall -Wextra -Werror "-$opt" "extension/src/$name.c" -o "extension/bin/${name}_$opt.exe"
  done
done
```

replay.json records the compiler and binutils versions used for this release. Builds on other toolchains can have different hashes. Run the checksum verification before rebuilding. The extension tests exercise the native analyzer and original executable behavior. Full neural lifting and training were not run on the extension.

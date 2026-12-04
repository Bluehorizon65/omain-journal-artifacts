# Omain executable benchmark and replay data · v2.0.0

Download **omain-reviewer-materials.zip** from the repository, extract it with an archive tool that preserves Unix permissions (e.g. unzip), then open reviewer_package/. The two figures are generated from the JSON execution records inside the ZIP. The numbered tables and figures of the earlier manuscript use the historical study design. Cite v1.0.0 for that deposit and v2.0.0 for this expanded replay.

## What was tested

The native analyzer reads each ELF binary and records the instruction count for each function it classifies as user code. The fixture runner then executes the binary. Every case stores stdin, the independent expected stdout and exit status, and the observed stdout, stderr and exit status. A pass requires all three observations to match, including empty stderr.

The release has ten original executables (two variants each of Fibonacci, Bubble Sort, Calculator, Prime Checker and String Reverse) and ten builds of five extension programs. All are Linux x86-64 ELF executables despite the .exe suffix. Original build flags and source are unavailable for the ten legacy files. They print built-in examples and receive empty stdin. Their fixed fixture outputs describe the behavior observed in the earlier deposit.

| Extension | Generated test domain | Independent Python reference |
|---|---|---|
| gcd | Two unsigned integers | math.gcd |
| run_count | One line of characters including spaces | Count contiguous groups with itertools.groupby |
| palindrome | Mirrored strings and randomly drawn strings | Compare the string to its reversal |
| bit_count | Unsigned 32-bit integers | int.bit_count |
| minmax | Nonempty lists of signed integers | min and max |

Each extension is built from its included C source at -O0 and -O2. Both variants receive identical cases. The default seed is 20261204 with 24 generated inputs per extension. The released run recorded 240 generated executions plus 44 fixed checks, with 284/284 fixture passes. These include repeated executions of the same inputs across optimization levels. They test the original programs and Omain's native analyzer. Source generation was not run on the extension programs.

The independent candidate replay compiles six archived C/C++ reconstructions and parses three Python reconstructions. It executes each candidate and its matched original on identical inputs. All 18 comparisons are retained: eight matched, ten differed on stdout, stderr or exit status. Generated inputs for the extensions are separate from those archived candidate cases.

## Directory and file guide

| Path inside the ZIP | Contents and use |
|---|---|
| originals/ | Ten historical test binaries, preserving their original bytes. |
| extension/src/ | The five small C programs. Inspect or edit these before rebuilding. |
| extension/bin/ | Executables built from those sources and shipped with this run. verify.py rebuilds them. |
| runs/fibonacci/ | Saved lifts, verification report and two generated instruction records from job_01ad7a51, linked to originals/fibonacci.exe. |
| runs/calculator/ | Saved lifts, verification report and two generated instruction records from job_ae62f34e, linked to originals/calculator_O0.exe. |
| runs/grade/ | Grade Analyzer executable and demo C source, three archived lifts, four inputs, 95 generated training records, validation and training reports from job_70349842, and a transcription of the demonstration grading policy with local paths removed. lifted.c is the recovered C; grade_analyzer.c is the demo source. |
| tools/ | Omain native analyzer and the plotting script used for this release. |
| figures/ | Plots of per-binary user-code instruction counts and per-program candidate agreement. |
| cases.json | Fixed regression fixtures, including edge cases and invalid input. Each entry is [stdin, expected stdout, expected exit code]. |
| verify.py and replay.json | Build and execute the fixtures. The report includes seed, compiler flags, source/binary hashes, tool versions, instruction counts and per-execution observations. |
| verify_lifts.py and lift_replay.json | Replay archived translations. Each row contains the original and candidate observations and the exact-match verdict. Local traceback paths are normalized. |
| SHA256SUMS | Checksums of the distributed contents, excluding the manifest itself. |

## Reproduce

Use Linux x86-64 with glibc, Python 3.10+, gcc, g++, GNU binutils, coreutils and Matplotlib. The release records the exact execution environment in replay.json. From the extracted reviewer_package directory:

```sh
sha256sum -c SHA256SUMS
python3 verify.py > replay.new.json && mv replay.new.json replay.json
python3 verify_lifts.py > lift_replay.new.json && mv lift_replay.new.json lift_replay.json
python3 tools/generate_phase1_ieee_graphs.py
```

Use a working copy: rerunning replaces the extension binaries, and the recorded snapshot checksums apply before regeneration. To explore different inputs run `python3 verify.py --seed 27 --samples 100 > another-run.json`. To plot that run, use it as replay.json in the working copy. The same seed reproduces the specified input stream in the release environment. Changing source, compiler or platform can change instructions, binary hashes, diagnostics or behavior. Missing tools or unsuccessful builds stop the replay. A candidate mismatch is a scientific observation and remains in lift_replay.json.

## Provenance and interpretation

The native analyzer and the historical test binaries originate from project revision e8c72bdc128b03004a80e013ae3dda98d6044a39. Stored JSONL training examples are archived inputs from individual runs, not independently validated labels or a held-out evaluation dataset. The grade run documents one configuration. The live benchmark uses fresh process observations and separately computed reference answers. The deposit contains no measured retrieval-speed, GPU-speedup, vulnerability-detection or token-compression experiment; its figures make no claims about those quantities.

**Artifact citation:** Omain project. Omain executable benchmark and replay data, version 2.0.0 (2026). GitHub. https://github.com/Bluehorizon65/omain-journal-artifacts/releases/tag/v2.0.0

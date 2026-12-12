# Omain evaluation artifacts

This repository holds the data and scripts behind two Omain studies.

- **v3.0.0 (current):** the HumanEval-Decompile evaluation of the Omain pipeline. The folders `omain_eval/` and `data/` hold it.
- **v2.0.0 (earlier):** the executable benchmark and replay data in `omain-reviewer-materials.zip`. It is described at the end of this file and is unchanged.

Archive: Zenodo, concept DOI [10.5281/zenodo.24824295](https://doi.org/10.5281/zenodo.24824295). The concept DOI always resolves to the newest version. Version 2.0.0 is [10.5281/zenodo.24824296](https://doi.org/10.5281/zenodo.24824296).

## v3.0.0: HumanEval-Decompile evaluation

The study compares the Omain pipeline with Ghidra, LLM4Decompile and zero-shot Qwen2.5 models. All of them run on 653 HumanEval-Decompile binaries (164 functions at O0 to O3, minus 3 that fail their own tests). Each candidate is recompiled and re-executed against the benchmark tests. The repository keeps every per-sample record, including failed and invalid runs.

### Layout

| Path | Contents |
|---|---|
| `omain_eval/results/` | Per-sample candidates (`*_candidates.jsonl`) and scores (`*_scored.jsonl`) for every method, retrieval, training and hardware CSVs, the claims map (`CLAIMS_MAP.md`), threats (`THREATS.md`), datasets (`DATASETS.md`), models with revisions (`MODELS.md`) and the measured environment (`env/`). |
| `omain_eval/results/invalid_*` | Runs found invalid and replaced. They are kept for transparency, and `docs/design_decisions.md` gives the reason for each. |
| `omain_eval/tables/` | Every table, as CSV and LaTeX, produced by `scripts/analyze.py` and `scripts/analyze2.py`. |
| `omain_eval/figures/` | Analysis figures. |
| `omain_eval/paper/` | The paper's figures, the scripts that draw them, the application screenshots used in Fig. 2, and `derived_counts.json` (counts quoted in the text that are not a table column). |
| `omain_eval/scripts/` | Benchmark builders, the scorer, baseline runners, retrieval and training wrappers, and analysis. |
| `omain_eval/ops/`, `omain_eval/stages/` | The resumable run chain, one shell file per stage. |
| `omain_eval/logs/` | Logs of every stage. |
| `omain_eval/docs/design_decisions.md` | Every non-obvious choice, with its reason. |
| `data/` | The 164-function subset list, the 60 fresh C programs and the own9 index. HumanEval-Decompile itself is not redistributed. Download it from LLM4Decompile at commit 85b364bf, as `results/env/downloads.md` explains. |
| `SHA256SUMS_v3.txt` | Checksums of every file in `omain_eval/` and `data/`. |

Local paths in logs and compiler messages are replaced with `$REPO` or `$HOME`. Nothing else in the records was changed.

### Reproduce

Run the commands from the repository root on Linux x86-64 with Python 3.12. `omain_eval/results/REPRO.md` lists the exact tool versions and the runtime of each stage.

```sh
sha256sum -c SHA256SUMS_v3.txt
python omain_eval/scripts/analyze.py && python omain_eval/scripts/analyze2.py   # tables/ and figures/ from the saved records
python omain_eval/paper/derived_counts.py                                       # counts quoted in the paper
python omain_eval/paper/paper_figures.py && python omain_eval/paper/draw_architecture.py
```

The full rerun (`bash omain_eval/ops/start_nohup.sh`) also needs gcc, clang, Ghidra 12.2, Ollama, a CUDA GPU, the Omain source code and the model weights listed in `MODELS.md`. Model weights are not redistributed.

**Validation run on 2026-12-12.** The analysis was re-run from this tree. Every value in the shipped tables was reproduced. The only change is one extra row, `omain_fresh`, in `failure_taxonomy.csv` and `frontier.csv`, because the fresh-program run finished after the shipped tables were made. The fresh results are in `tables/fresh_wholeprogram.csv`. `derived_counts.json` and the paper figures were also reproduced from this tree.

### Licence

The data and documentation are under CC BY 4.0, the same licence as earlier versions of this deposit.

### Citation

See `CITATION.cff`. Please cite the Zenodo version DOI of the release you used.

---

## v2.0.0: Omain executable benchmark and replay data

Download **omain-reviewer-materials.zip** from the repository, extract it with an archive tool that preserves Unix permissions (e.g. unzip), then open reviewer_package/. The two figures are generated from the JSON execution records inside the ZIP. The numbered tables and figures of the earlier manuscript use the historical study design. Cite v1.0.0 for that deposit and v2.0.0 for this expanded replay.

### What was tested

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

### Directory and file guide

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

### Reproduce

Use Linux x86-64 with glibc, Python 3.10+, gcc, g++, GNU binutils, coreutils and Matplotlib. The release records the exact execution environment in replay.json. From the extracted reviewer_package directory:

```sh
sha256sum -c SHA256SUMS
python3 verify.py > replay.new.json && mv replay.new.json replay.json
python3 verify_lifts.py > lift_replay.new.json && mv lift_replay.new.json lift_replay.json
python3 tools/generate_phase1_ieee_graphs.py
```

Use a working copy: rerunning replaces the extension binaries, and the recorded snapshot checksums apply before regeneration. To explore different inputs run `python3 verify.py --seed 27 --samples 100 > another-run.json`. To plot that run, use it as replay.json in the working copy. The same seed reproduces the specified input stream in the release environment. Changing source, compiler or platform can change instructions, binary hashes, diagnostics or behavior. Missing tools or unsuccessful builds stop the replay. A candidate mismatch is a scientific observation and remains in lift_replay.json.

### Provenance and interpretation

The native analyzer and the historical test binaries originate from project revision e8c72bdc128b03004a80e013ae3dda98d6044a39. Stored JSONL training examples are archived inputs from individual runs, not independently validated labels or a held-out evaluation dataset. The grade run documents one configuration. The live benchmark uses fresh process observations and separately computed reference answers. The deposit contains no measured retrieval-speed, GPU-speedup, vulnerability-detection or token-compression experiment; its figures make no claims about those quantities.

**Artifact citation:** Omain project. Omain executable benchmark and replay data, version 2.0.0 (2026). GitHub. https://github.com/Bluehorizon65/omain-journal-artifacts/releases/tag/v2.0.0

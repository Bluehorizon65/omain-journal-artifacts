# Data and code availability (draft for the authors)

**Statement (draft).** The Omain source code, the evaluation scripts (benchmark builders, scorer, baseline runners, analysis), all
per-sample result files (JSONL/CSV), the tables and figures of this paper, and the logs of every run are available at
[REPOSITORY LINK, to be added by the authors] and archived at [ZENODO DOI, to be added]. HumanEval-Decompile is obtained from the
LLM4Decompile repository (commit 85b364bf); the retrieval corpus is built from the public repositories and commits listed in
env/downloads.md. Model weights are not redistributed; they are downloaded from Hugging Face / Ollama at the revisions in MODELS.md.
The trained adapter is not released: its base model (Qwen2.5-3B-Instruct) is under the Qwen Research License.

Decisions left to the authors: software license (no LICENSE file yet, D23), public repository link, Zenodo upload.

## SoftwareX-style metadata table

| Nr | Code metadata | Value |
|---|---|---|
| C1 | Current code version | git commit efffb7cb87384806d5d8838696f5be7179c4f0c0 (+ omain_eval evaluation scripts) |
| C2 | Permanent link to code | [to be added] |
| C3 | Reproducible capsule | omain_artifacts_2026-12-10.zip (supplement) |
| C4 | Legal code license | [to be chosen by the authors; no LICENSE file yet] |
| C5 | Versioning system | git |
| C6 | Languages, tools, services | Python 3.12, C (gcc 13.3 / clang 18.1), Ghidra 12.2, Ollama 0.31.1, PyTorch 2.14.1, Unsloth 2026.11.13 |
| C7 | Requirements and dependencies | requirements.txt (resolves in a fresh environment); full list results/env/pip_freeze.txt |
| C8 | Developer documentation | README.md; omain_eval/results/REPRO.md |
| C9 | Hardware used (measured) | x86-64 Linux, 15 GB RAM, NVIDIA RTX 4070 12 GB; adapter training peaked at 4.85-7.37 GB (trainer-reported) and completed under emulated 4 GB caps |
| C10 | Support email | [corresponding author] |

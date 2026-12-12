# Downloads (URL, version, SHA256)

| What | Version | URL | SHA256 | Verified |
|---|---|---|---|---|
| Ghidra | 12.2 (build 2026-10-16) | https://github.com/NationalSecurityAgency/ghidra/releases/download/Ghidra_12.2_build/ghidra_12.2_PUBLIC_20261016.zip | 2c2cd776db3c1f6a097ba418922378ac3649cadd5e844a6f5f088ae628a7be67 | matches the GitHub release digest |
| Temurin JDK (needed by Ghidra 12.2: `application.java.min=25`) | 25.0.5.1+2 | https://github.com/adoptium/temurin25-binaries/releases/download/jdk-25.0.5.1%2B2/OpenJDK25U-jdk_x64_linux_hotspot_25.0.5.1_2.tar.gz | 760f91b22c3efc9bd1b64ff950598231be82928cc807e30691a0e7a2995a62c0 | matches the published .sha256.txt |
| HumanEval-Decompile (LLM4Decompile) | repo commit 85b364bf093eb2ee4f3687cfe38a203fca89f23e | https://raw.githubusercontent.com/albertan017/LLM4Decompile/85b364bf093eb2ee4f3687cfe38a203fca89f23e/legacy-test/decompile-eval-executable-gcc-obj.json | d4032271d87eeb37a4190c9096f6dd0c8ef4d65db8df1e42c0265b1fe074bbd8 | 656 rows (164 x O0-O3) |
| LLM4Decompile reference scripts (to check prompts) | same commit | evaluation/run_evaluation_llm4decompile.py, ghidra/demo.py, ghidra/decompile.py, ghidra/README.md, README.md, saved in `omain_eval/work/llm4d_ref/` | n/a | sizes match the repo tree |
| Python packages in omain_eval/.venv (PyPI) | scipy 1.18.1, sentence-transformers 6.3.0, scikit-learn 1.9.1, lizard 1.26.1, pytest 9.2.0, pytest-cov 7.1.0, coverage 7.18.0 | pypi.org | pip-verified wheels | torch 2.14.1+cu130, transformers 5.17.0, bitsandbytes 0.50.2, pandas, matplotlib, datasets, requests, unsloth 2026.11.13 are reused read-only from Omain's env via `omain_env_readonly.pth` |
| Ollama nomic-embed-text | already present (0a109f422b47) | n/a | n/a | no pull needed |

Install locations: `~/tools/ghidra -> ~/tools/ghidra_12.2_PUBLIC`, `~/tools/jdk25 -> ~/tools/jdk/jdk-25.0.5.1+2`. Archives deleted after checking (disk budget). Ghidra's `support/launch.properties` has `JAVA_HOME_OVERRIDE=$HOME/tools/jdk25`.

Models are downloaded by the Phase B stages (HF `LLM4Binary/*`, `Qwen/*`) and deleted after each run (`scripts/purge_model.py`). Their commit hashes are in the HF cache metadata at download time; add them here in Phase C.

## Retrieval corpus (s08), git clone --depth 1 (commit = version)
- curl: https://github.com/curl/curl @ 4b5334b58dfc97735a3f7f83a15eaeac64e6c7fb
- linux: https://github.com/torvalds/linux @ 07aa4b02beee4a457f4d96b3a26d1a51faa2538f
- lua: https://github.com/lua/lua @ 84f4a3763ce47e4a517e719d821275ce2625b20b
- openssl: https://github.com/openssl/openssl @ 3733e3e5032ce5cac5ad63d5ebd1cc0bb61230a9
- redis: https://github.com/redis/redis @ ff28c55fcc15a84016b2e5571713406d09b8fc01
- sqlite: https://github.com/sqlite/sqlite @ b5cfd9aae8ea50bfb1a31b9171f06379220bb9f2
- TheAlgorithms_C: https://github.com/TheAlgorithms/C @ e5dad3fa8def3726ec850ca66a7f51521f8ad393
- zlib: https://github.com/madler/zlib @ a28e8d5acad59823917e4e556a87584a803ac15e
- openssl and linux cloned 2026-12-10 ~09:20 after the 01:26 attempt failed (network TLS interception, logs/s08_retrieval.log)
- ruff (lint for T19): pip install ruff -> ruff 0.17.6, 2026-12-10, PyPI

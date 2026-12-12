# Models

Revision = Hugging Face commit of the repository's main branch, read from the HF API on 2026-12-10 (the runs used main;
weights were deleted after each run to save disk, scripts/purge_model.py). License from the model card.
**Research-only licenses are flagged.**

| Model | Used for | Revision (HF commit) | Quantization | License |
|---|---|---|---|---|
| LLM4Binary/llm4decompile-1.3b-v1.5 | baseline End (asm -> C) | 06291f5a44ffb97e437ff5a8e01918ae84a10ee4 | bf16 | MIT |
| LLM4Binary/llm4decompile-6.7b-v1.5 | baseline End | 618bfccdc6166ac2d7648f3554033844724c1e89 | 4-bit NF4 (bitsandbytes) to fit 12 GB | MIT |
| LLM4Binary/llm4decompile-1.3b-v2 | baseline Ref (refines Ghidra output) | a347dabcb1ea9f21c9339bd764c150262e993b95 | bf16 | MIT |
| LLM4Binary/llm4decompile-6.7b-v2 | baseline Ref | ec74ee7d467c5ea951690ba3c5a889951e753ae3 | 4-bit NF4 | MIT |
| Qwen/Qwen2.5-0.5B-Instruct | zero-shot baseline | 7ae557604adf67be50417f59c2c2f167def9a775 | bf16 | Apache-2.0 |
| Qwen/Qwen2.5-1.5B-Instruct | zero-shot baseline | 989aa7980e4cf806f80c7fef2b1adb7bc71aa306 | bf16 | Apache-2.0 |
| Qwen/Qwen2.5-3B-Instruct | zero-shot baseline | aa8e72537993ba99e69dfaafa59ed015b17504d1 | bf16 | **Qwen Research License (research-only)** |
| Qwen/Qwen2.5-7B-Instruct | zero-shot baseline | a09a35458c702b33eeacc393d103063234e8bc28 | 4-bit NF4 | Apache-2.0 |
| Qwen/Qwen2.5-Coder-1.5B-Instruct | zero-shot baseline | 2e1fd397ee46e1388853d2af2c993145b0f1098a | bf16 | Apache-2.0 |
| Qwen/Qwen2.5-Coder-7B-Instruct | zero-shot baseline | c03e6d358207e414f1eca0bb1891e29f1db0e242 | 4-bit NF4 | Apache-2.0 |
| Ollama qwen2.5-coder:7b | Omain's lifting / repair model (its default) | Ollama digest dae161e27b0e | Ollama default (Q4_K_M GGUF) | Apache-2.0 (Qwen2.5-Coder-7B) |
| Ollama nomic-embed-text | retrieval embeddings (768-d) | Ollama digest 0a109f422b47 | as shipped | Apache-2.0 |
| Qwen2.5-3B-Instruct, local copy $HOME/omain_models/qwen2.5-3b-instruct | Omain's adapter training base (QLoRA, 4-bit via Unsloth) | local copy (not re-hashed) | 4-bit | **Qwen Research License (research-only)**: a released adapter inherits this restriction |

Tools: Ghidra 12.2 (Apache-2.0), JDK Temurin 25.0.5.1 (GPL-2.0 with Classpath Exception), gcc 13.3.0, clang 18.1.3, Ollama 0.31.1.
Settings for all generative baselines: greedy decoding, max_new_tokens 512, seed 1234 (frozen). Omain's own sampling settings are its
defaults (source not modified). Omain's trainer hard-codes seed 3407; scripts/train_seeded.py overrides only the seed for the 5-seed runs.

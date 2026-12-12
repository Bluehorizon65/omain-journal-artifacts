"""Runs Omain's real trainer (phase2_engine.auto_trainer, unmodified) with a chosen seed.
auto_trainer hard-codes seed=3407 (SFTConfig) and random_state=3407 (LoRA init) and has no --seed flag;
this wrapper only overrides those two values. usage: train_seeded.py <auto_trainer args> --seed N"""
import sys, runpy, logging
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
i = sys.argv.index("--seed"); seed = int(sys.argv[i + 1]); del sys.argv[i:i + 2]
from unsloth import FastLanguageModel  # import unsloth before trl/transformers (its patches need that order)
import trl
_cfg = trl.SFTConfig.__init__
def _init(self, *a, **k):
    _cfg(self, *a, **{**k, "seed": seed, "data_seed": seed})
trl.SFTConfig.__init__ = _init
_peft = FastLanguageModel.get_peft_model
FastLanguageModel.get_peft_model = staticmethod(lambda *a, **k: _peft(*a, **{**k, "random_state": seed}))
print(f"[train_seeded] seed={seed}", flush=True)
sys.argv[0] = "auto_trainer"
runpy.run_module("phase2_engine.auto_trainer", run_name="__main__", alter_sys=True)

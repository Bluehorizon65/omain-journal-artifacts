"""Thin wrapper around Omain's REAL Phase-1 code (phase1_engine/*). Omain's source is not modified.

omain_decompile() replays exactly the C path of backend/orchestrator.py stages 1-4
(NativeBinaryAnalyzer -> PipelineClient -> SemanticAnalyzer.propose_test_inputs / capture_reference_outputs /
lift_to_c -> CompilerVerifier.verify_and_reflect, incl. the draft tournament and the escalation round).
Keep it in sync with orchestrator.py if that file changes (see docs/design_decisions.md).

Omain works on WHOLE executables, not single functions: it is run on the whole benchmark binary
(target function + the benchmark's test main) and the candidate returned to the scorer is Omain's final C
with its main() definition removed (the scorer links the benchmark's own test main).

omain_decompile returns: code, attempts, compile_errors (one entry per attempt; "" when that attempt compiled),
seconds, peak_vram_mb (device-wide nvidia-smi peak during the call: includes the Ollama model's resident memory),
plus diagnostic fields (gates, behavior_verified, ...).
max_attempts=None -> Omain's own default (orchestrator: 7 attempts, 3 drafts, + escalation round).
max_attempts=t    -> t repair attempts after the first draft (t+1 compile attempts), 1 draft, no escalation.
"""
import asyncio
import os
import re
import shutil
import subprocess
import sys
import tempfile
import threading
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from phase1_engine.native_analyzer import NativeBinaryAnalyzer  # noqa: E402
from phase1_engine.pipeline_client import PipelineClient  # noqa: E402
from phase1_engine.semantic_analyzer import SemanticAnalyzer  # noqa: E402
from phase1_engine.verifier import CompilerVerifier, capture_reference_outputs  # noqa: E402
from phase2_engine.dataset_synthesizer import extract_c_function  # noqa: E402

MODEL = os.environ.get("OMAIN_MODEL", "qwen2.5-coder:7b")  # backend/schemas.py default model_name
WORK = ROOT / "omain_eval" / "work" / "omain"
STUB_MAIN = "\nint main(void) { return 0; }\n"
# same prelude the scorer prepends (scripts/score.py), so repair targets the scorer's compile conditions
from score import PRELUDE  # noqa: E402


class _VramPeak:
    """Samples device-wide GPU memory (nvidia-smi) every 0.5 s while a call runs."""

    def __init__(self):
        self.peak, self._stop = 0, threading.Event()

    def __enter__(self):
        def loop():
            while not self._stop.is_set():
                try:
                    v = subprocess.run(["nvidia-smi", "--query-gpu=memory.used", "--format=csv,noheader,nounits"],
                                       capture_output=True, text=True, timeout=5).stdout.split()
                    self.peak = max(self.peak, int(v[0]))
                except Exception:  # noqa: BLE001
                    pass
                self._stop.wait(0.5)
        self._t = threading.Thread(target=loop, daemon=True)
        self._t.start()
        return self

    def __exit__(self, *a):
        self._stop.set()
        self._t.join(timeout=2)


def strip_main(code: str) -> str:
    """Removes the main() definition so the scorer can link the benchmark's own test main."""
    m = extract_c_function(code, "main")
    return code.replace(m, "").strip() + "\n" if m else code


def _compile_errors(history):
    return [h.diagnostics if h.gate == "compile" else "" for h in history]


async def _decompile(binary: Path, ws: Path, max_attempts):
    name = binary.stem if binary.stem != "bin" else binary.parent.name
    ctx = await asyncio.to_thread(NativeBinaryAnalyzer(binary).analyze, ws, name)
    if not ctx.user_functions:  # same condition the orchestrator rejects (stripped / unsupported ELF)
        raise RuntimeError("UNSUPPORTED: no user functions found (stripped or unsupported binary)")
    async with PipelineClient() as client:
        pipe = await client.run_pipeline(binary, ws, binary_ctx=ctx)
    pseudo_c = Path(pipe.final_c_source_path).read_text(encoding="utf-8")
    agent = SemanticAnalyzer(model_name=MODEL)
    inputs = await agent.propose_test_inputs(pseudo_c, ctx)
    reference = await asyncio.to_thread(capture_reference_outputs, binary, inputs, ws)
    agent.observed = reference or {}
    c_draft = await agent.lift_to_c(pseudo_c, ctx)

    async def verify(code, attempts, relift=None, drafts=1):
        o = await CompilerVerifier(agent, attempts, drafts).verify_and_reflect(
            code, ws, name, "c", reference, None, ctx, relift)
        # both rounds share verified_source_path: snapshot this round's source now (as orchestrator.py does)
        return o, Path(o.verified_source_path).read_text(encoding="utf-8")

    rounds = []
    if max_attempts is None:  # orchestrator.py stage 4 (C anchor), verbatim parameters
        out, code = await verify(c_draft, 7, lambda n: agent.lift_to_c(pseudo_c, ctx, temperature=0.3 + 0.2 * n), drafts=3)
        rounds.append(out)
        if out.behavior_verified is False:
            out2, code2 = await verify(await agent.lift_to_c(pseudo_c, ctx, temperature=0.5), 7,
                                       lambda n: agent.lift_to_c(pseudo_c, ctx, temperature=0.4 + 0.2 * n), drafts=2)
            rounds.append(out2)
            passed = lambda o: sum(c.passed for c in o.behavior_cases)  # noqa: E731
            if not passed(out) > passed(out2):  # orchestrator keeps round 1 only if it matched MORE cases
                out, code = out2, code2
    else:
        out, code = await verify(c_draft, max_attempts + 1)
        rounds.append(out)
    history = [h for r in rounds for h in r.history]
    return dict(
        code=strip_main(code), full_code=code,
        attempts=sum(r.attempts_used for r in rounds),
        compile_errors=_compile_errors(history),
        gates=[h.gate for h in history],
        is_verified=out.is_verified, behavior_verified=out.behavior_verified,
        reference_cases=len(reference or {}), escalated=len(rounds) > 1,
        user_functions=list(ctx.user_functions),
    )


def omain_decompile(binary_path, func_name, asm_path, max_attempts=None):
    binary = Path(binary_path).resolve()
    WORK.mkdir(parents=True, exist_ok=True)
    ws = Path(tempfile.mkdtemp(prefix=binary.parent.name + "_", dir=WORK))
    t0 = time.time()
    try:
        with _VramPeak() as vp:
            o = asyncio.run(_decompile(binary, ws, max_attempts))
        o["target_found"] = extract_c_function(o["code"], func_name) is not None
        return dict(o, seconds=round(time.time() - t0, 2), peak_vram_mb=vp.peak, model=MODEL)
    finally:
        shutil.rmtree(ws, ignore_errors=True)  # disk budget: keep only the returned code


async def _repair(code: str, ws: Path, max_attempts: int):
    agent = SemanticAnalyzer(model_name=MODEL)
    # no binary context and no reference runs: only the compile -> diagnostics -> LLM reflection loop
    out = await CompilerVerifier(agent, max_attempts + 1).verify_and_reflect(
        PRELUDE + code + STUB_MAIN, ws, "candidate", "c", None, None, None, None)
    fixed = Path(out.verified_source_path).read_text(encoding="utf-8")
    return dict(code=strip_main(fixed), attempts=out.attempts_used, compile_errors=_compile_errors(out.history),
                gates=[h.gate for h in out.history], is_verified=out.is_verified)


def omain_repair(code, func_name, max_attempts=3):
    """Compile->error->LLM-reflection loop on an existing candidate function. The candidate gets the scorer's
    prelude and a stub main (so it can be linked); the stub main is removed again afterwards.
    Return dict(code, attempts, compile_errors, seconds)."""
    WORK.mkdir(parents=True, exist_ok=True)
    ws = Path(tempfile.mkdtemp(prefix="repair_", dir=WORK))
    t0 = time.time()
    try:
        code = re.sub(r"```[a-z]*", "", code or "")
        o = asyncio.run(_repair(code, ws, max_attempts))
        o["target_found"] = extract_c_function(o["code"], func_name) is not None
        return dict(o, seconds=round(time.time() - t0, 2), model=MODEL)
    finally:
        shutil.rmtree(ws, ignore_errors=True)

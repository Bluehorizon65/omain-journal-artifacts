"""Compact print figures for the drafts, drawn only from omain_eval/tables/*.csv and omain_eval/paper/screenshots screenshots.
Outputs (shared/figures/): fig_passrate, fig_retrieval_task, fig_hwcap, fig_app_2panel (.png 300 dpi + .pdf)."""
import csv, pathlib
import matplotlib; matplotlib.use("Agg")
import matplotlib.pyplot as plt
from PIL import Image
ROOT = pathlib.Path(__file__).resolve().parents[2]; T = ROOT / "omain_eval/tables"; OUT = ROOT / "omain_eval/paper/figures"
plt.rcParams.update({"font.size": 7, "font.family": "DejaVu Sans", "axes.spines.top": False, "axes.spines.right": False})
def save(fig, name):
    for e in ("png", "pdf"): fig.savefig(OUT / f"{name}.{e}", dpi=300, bbox_inches="tight")
    plt.close(fig)
NAMES = {"ghidra+omain_repair": "Ghidra + Omain repair", "ghidra": "Ghidra", "llm4d_ref6p7b4bit": "LLM4D-Ref-6.7B (4-bit)",
         "llm4d_ref1p3b": "LLM4D-Ref-1.3B", "llm4d_end6p7b4bit": "LLM4D-End-6.7B (4-bit)", "llm4d_end1p3b+omain_repair": "LLM4D-End-1.3B + Omain repair",
         "llm4d_end1p3b": "LLM4D-End-1.3B", "zs_Qwen2.5-Coder-7B-Instruct_4bit": "Qwen2.5-Coder-7B zero-shot (4-bit)", "omain": "Omain",
         "zs_Qwen2.5-7B-Instruct_4bit": "Qwen2.5-7B zero-shot (4-bit)", "zs_Qwen2.5-0.5B-Instruct": "Qwen2.5-0.5B zero-shot",
         "zs_Qwen2.5-3B-Instruct": "Qwen2.5-3B zero-shot", "zs_Qwen2.5-Coder-1.5B-Instruct": "Qwen2.5-Coder-1.5B zero-shot", "zs_Qwen2.5-1.5B-Instruct": "Qwen2.5-1.5B zero-shot"}
# 1) pass rate, N = 653 only (omain_fresh is a different set and is excluded)
rows = [r for r in csv.DictReader(open(T / "main_passrate.csv")) if r["opt"] == "ALL" and r["method"] in NAMES]
rows.sort(key=lambda r: float(r["rate"]))
fig, ax = plt.subplots(figsize=(5.0, 2.9))
y = range(len(rows)); rate = [100 * float(r["rate"]) for r in rows]
lo = [100 * (float(r["rate"]) - float(r["ci_lo"])) for r in rows]; hi = [100 * (float(r["ci_hi"]) - float(r["rate"])) for r in rows]
col = ["#444444" if "omain" in r["method"] else "#bbbbbb" for r in rows]
ax.barh(list(y), rate, xerr=[lo, hi], color=col, error_kw=dict(lw=0.6, capsize=1.5), height=0.7)
ax.set_yticks(list(y)); ax.set_yticklabels([NAMES[r["method"]] for r in rows])
for i, r in enumerate(rows): ax.text(100 * float(r["ci_hi"]) + 0.8, i, f'{r["passed"]}/{r["n"]}', va="center", fontsize=6)
ax.set_xlabel("Samples passing the benchmark's tests (%), 95% Wilson interval"); ax.set_xlim(0, 82)
save(fig, "fig_passrate")
# 2) retrieval task: Hit@10 vs index size, Omain vs Ghidra queries, fp32 and 4-bit per-dimension
fig, ax = plt.subplots(figsize=(3.6, 2.2))
for src, mk in (("omain", "o"), ("ghidra", "s")):
    rr = list(csv.DictReader(open(T / f"retrieval_task_{src}.csv")))
    for scheme, ls in (("fp32", "-"), ("4bit_perdim", "--")):
        pts = [(int(r["size"]), float(r["hit10"])) for r in rr if r["scheme"] == scheme]
        ax.plot([p[0] for p in pts], [p[1] for p in pts], ls=ls, marker=mk, color="black", ms=3.5, lw=0.9,
                label=f'{"Omain" if src == "omain" else "Ghidra"} output, {"float32" if scheme == "fp32" else "4-bit"}')
ax.set_xscale("log"); ax.set_xticks([1000, 10000, 50000]); ax.set_xticklabels(["1k", "10k", "50k"])
ax.set_xlabel("Functions in the index"); ax.set_ylabel("Hit@10 (300 queries)"); ax.set_ylim(0.2, 0.42); ax.legend(fontsize=5.8, frameon=False, loc="lower left")
save(fig, "fig_retrieval_task")
# 3) per-process memory cap: peak device memory vs cap
rr = [r for r in csv.DictReader(open(T / "hwcap.csv")) if r["method"] == "capmem" and r["outcome"] == "ok"]
cap = [int(r["cap_gb"]) for r in rr]; peak = [float(r["peak_mb"]) / 1024 for r in rr]
fig, ax = plt.subplots(figsize=(3.2, 2.0))
ax.plot(cap, cap, ls=":", color="black", lw=0.8, label="cap"); ax.plot(cap, peak, marker="o", color="black", ms=3.5, lw=0.9, label="peak device memory (all runs completed)")
ax.set_xlabel("Emulated GPU memory cap (GiB)"); ax.set_ylabel("GiB"); ax.legend(fontsize=5.8, frameon=False); ax.set_xticks(cap)
save(fig, "fig_hwcap")
# 4) app: verification and training panels side by side, cropped to the main area (no sidebar, no event log)
W2 = ROOT / "omain_eval/paper/screenshots"
ims = [Image.open(W2 / f).convert("RGB").crop((300, 62, 1600, 790)) for f in ("s3_verify.png", "s4_train.png")]
w, h = ims[0].size; pad = 24
canvas = Image.new("RGB", (2 * w + pad, h + 40), "white"); from PIL import ImageDraw, ImageFont
dr = ImageDraw.Draw(canvas); f = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 28)
for i, im in enumerate(ims): canvas.paste(im, (i * (w + pad), 40)); dr.text((i * (w + pad) + 4, 4), "(a)" if i == 0 else "(b)", fill="black", font=f)
canvas.save(OUT / "fig_app_2panel.png", dpi=(300, 300)); canvas.save(OUT / "fig_app_2panel.pdf", resolution=200)
print("saved 4 figures")

"""Draw Fig. 1 (Omain architecture) with factual labels only (stage names from backend/orchestrator.py and the app's stage list).
Output: shared/figures/fig_architecture.{png,pdf} (300 dpi, greyscale-safe)."""
import matplotlib; matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch
OUT = __import__("pathlib").Path(__file__).resolve().parents[0] / "figures/fig_architecture"
fig, ax = plt.subplots(figsize=(6.4, 4.6)); ax.set_xlim(0, 100); ax.set_ylim(0, 72); ax.axis("off")
W, H = 24, 8.5; XS = [3, 37, 71]; FS = 7.2; G = "#e3e3e3"
def box(x, y, t, fc="white", w=W, h=H):
    ax.add_patch(FancyBboxPatch((x, y), w, h, boxstyle="round,pad=0.3,rounding_size=1", fc=fc, ec="black", lw=0.9))
    ax.text(x + w / 2, y + h / 2, t, ha="center", va="center", fontsize=FS, linespacing=1.15)
def arr(p, q, txt=None, dx=0, dy=1.4, ls="-"):
    ax.annotate("", q, p, arrowprops=dict(arrowstyle="-|>", lw=0.8, color="black", ls=ls, shrinkA=0, shrinkB=0))
    if txt: ax.text((p[0] + q[0]) / 2 + dx, (p[1] + q[1]) / 2 + dy, txt, ha="center", fontsize=6.4, style="italic")
def row(y, labels, fills=None):
    for i, (x, t) in enumerate(zip(XS, labels)): box(x, y, t, fc=(fills or [None] * 3)[i] or "white")
    for a, b in zip(XS, XS[1:]): arr((a + W + 0.6, y + H / 2), (b - 0.6, y + H / 2))
ax.text(1, 69.5, "Phase 1: decompile and verify", fontsize=8, weight="bold")
row(58, ["Read executable\n(LIEF parser)", "Remove runtime code\nfilter, Eq. (1)", "Build CFG and SSA\n(Capstone)"])
row(43, ["Lift to C with an LLM\n(local Ollama model)", "Compile gate\nEq. (2)", "Output gate: compare\nwith original output"], [None, G, G])
box(37, 29.5, "Repair with the LLM from errors\nor output difference, Eq. (3)", w=58, h=7)
arr((XS[2] + W / 2, 58 - 0.6), (XS[0] + W / 2, 43 + H + 0.6))                       # row1 -> row2 (diagonal)
arr((XS[1] + 6, 43 - 0.6), (XS[1] + 6, 36.5 + 0.6), "fail", dx=-4, dy=-1)
arr((XS[2] + 6, 43 - 0.6), (XS[2] + 6, 36.5 + 0.6), "fail", dx=-4, dy=-1)
arr((XS[1] + 18, 36.5 + 0.6), (XS[1] + 18, 43 - 0.6), "retry", dx=4.5, dy=-1)
ax.plot([0.5, 99.5], [26.5, 26.5], ls=(0, (3, 2)), lw=0.6, color="black")
ax.text(1, 23.2, "Phase 2: retrieve, train and package", fontsize=8, weight="bold")
row(11.5, ["Verified C, then\nC++17 and Python 3", "Instruction records\n(JSONL + binary hash)", "4-bit vector index\nEqs. (4) and (5)"])
row(0.5, ["Memory guard picks\nGPU tier, Eq. (7)", "LoRA adapter training\nEq. (6)", "Package: source, tests,\nadapter, index, service"])
ax.annotate("", (XS[0] + W / 2, 11.5 + H + 0.6), (95.6, 43 - 0.6), arrowprops=dict(arrowstyle="-|>", lw=0.8, color="black", connectionstyle="angle,angleA=-90,angleB=0,rad=0", shrinkA=0, shrinkB=0))
ax.text(96.8, 30, "pass", fontsize=6.4, style="italic", rotation=90, va="center")
arr((XS[2] + W / 2, 11.5 - 0.6), (XS[0] + W / 2, 0.5 + H + 0.6))
for ext in ("png", "pdf"): fig.savefig(f"{OUT}.{ext}", dpi=300, bbox_inches="tight")
print("saved", OUT)

"""Extended figures/tables (run after analyze.py). Every figure is skipped with a note if its input is missing."""
import glob, pathlib, numpy as np, pandas as pd, matplotlib; matplotlib.use("Agg"); import matplotlib.pyplot as plt
from common import RES, PACK, ROOT
FIG = PACK / "figures"; TAB = PACK / "tables"; notes = []
plt.rcParams.update({"font.size": 9, "axes.spines.top": False, "axes.spines.right": False})
def save(fig, n): fig.tight_layout(); fig.savefig(FIG / f"{n}.png", dpi=300); fig.savefig(FIG / f"{n}.pdf"); plt.close(fig)
from common import load_scored  # D34
ALL = load_scored(); S = {k: v for k, v in ALL.items() if "__" not in k and not k.startswith("omain_t") and "+" not in k}
if S:  # F8 frontier: accuracy vs VRAM and vs seconds/sample
    rows = [dict(method=k, rate=d.passed.mean(), vram_gb=(d.peak_vram_mb.fillna(0).median() / 1024), sec=d.seconds.fillna(0).median()) for k, d in S.items()]
    T = pd.DataFrame(rows); T.to_csv(TAB / "frontier.csv", index=False)
    for col, lab, n in [("vram_gb", "Median peak VRAM (GB)", "F8a_frontier_vram"), ("sec", "Median seconds per sample", "F8b_frontier_time")]:
        fig, ax = plt.subplots(figsize=(4.5, 3.2)); ax.scatter(T[col], T.rate)
        for _, r in T.iterrows(): ax.annotate(r.method, (r[col], r.rate), fontsize=5, xytext=(2, 2), textcoords="offset points")
        ax.set_xlabel(lab); ax.set_ylabel("Strict re-executability"); save(fig, n)
    # F9 failure taxonomy
    if all("category" in d for d in S.values()):
        C = pd.DataFrame({k: d.category.value_counts(normalize=True) for k, d in S.items()}).fillna(0).T; C.to_csv(TAB / "failure_taxonomy.csv")
        fig, ax = plt.subplots(figsize=(6, 3.4)); C.plot(kind="barh", stacked=True, ax=ax, width=0.8); ax.set_xlabel("Fraction of samples"); ax.legend(fontsize=6, bbox_to_anchor=(1, 1)); save(fig, "F9_failure_taxonomy")
    else: notes.append("MISSING category column (rerun score.py)")
    # F10 variants (files named <method>__<variant>_scored.jsonl, e.g. omain__clang, omain__stripped)
    V = {k: d for k, d in ALL.items() if "__" in k}
    sub = set((ROOT / "data/subset164.txt").read_text().split())  # same 164 ids, default gcc build, for reference
    V.update({f"{m}__gcc_default": ALL[m][ALL[m].id.isin(sub)] for m in ("ghidra", "omain") if m in ALL})
    if V:
        T2 = pd.DataFrame([dict(method=k.split("__")[0], variant=k.split("__")[1], rate=d.passed.mean(), n=len(d)) for k, d in V.items()]); T2.to_csv(TAB / "robustness.csv", index=False)
        fig, ax = plt.subplots(figsize=(5, 3)); T2.pivot(index="method", columns="variant", values="rate").plot(kind="bar", ax=ax); ax.set_ylabel("Strict re-executability"); save(fig, "F10_robustness")
    else: notes.append("MISSING robustness (clang/stripped) results")
m = RES / "metrics.csv"
if m.exists():
    M = pd.read_csv(m); g = M.groupby("method")[["edit_sim", "len_ratio", "ccn_ratio", "ident_jaccard"]].mean(); g = g[~g.index.str.startswith("phaseA")]; g.to_csv(TAB / "secondary_metrics.csv")
    fig, axs = plt.subplots(1, 3, figsize=(8, 2.8))
    for ax, c in zip(axs, ["edit_sim", "ccn_ratio", "ident_jaccard"]): g[c].plot(kind="barh", ax=ax); ax.set_xlabel(c)
    save(fig, "F11_secondary_metrics")
else: notes.append("MISSING metrics.csv")
h = RES / "hwcap.csv"
if h.exists():
    H = pd.read_csv(h); H.to_csv(TAB / "hwcap.csv", index=False); fig, ax = plt.subplots(figsize=(4.5, 3))
    d = H[(H.method == "capmem") & (H.guard == "on")].sort_values("cap_gb")  # capmem: device peak = trainer only (ballast rows include the ballast)
    ax.plot(d.cap_gb, d.peak_mb / 1024, marker="o", label="peak VRAM used (capmem)")
    ax.plot(d.cap_gb, d.cap_gb, ls="--", c="grey", label="VRAM cap")
    for x, y, o in zip(d.cap_gb, d.peak_mb / 1024, d.outcome): ax.annotate(o, (x, y), fontsize=6, xytext=(0, -10), textcoords="offset points", ha="center")
    ax.set_xlabel("VRAM cap (GB)"); ax.set_ylabel("GB"); ax.legend(fontsize=7); save(fig, "F12_hw_adaptivity")
else: notes.append("MISSING hwcap.csv")
for f in glob.glob(str(RES / "retrieval_task_*.csv")):
    R = pd.read_csv(f); R.to_csv(TAB / pathlib.Path(f).name, index=False); fig, ax = plt.subplots(figsize=(5, 3))
    for s, d in R.groupby("scheme"): ax.plot(d["size"], d.hit10, marker="o", label=s)
    ax.set_xscale("log"); ax.set_xlabel("Index size"); ax.set_ylabel("Hit@10 (binary->source)"); ax.legend(fontsize=5); save(fig, "F13_" + pathlib.Path(f).stem)
g = sorted(glob.glob(str(RES / "gpu_run*.csv")))
if g:
    fig, ax = plt.subplots(2, 1, figsize=(5, 4), sharex=True)
    for f in g:
        d = pd.read_csv(f); ax[0].plot(d.t, d.mem_mb / 1024, lw=.8); 
        if "power_w" in d: ax[1].plot(d.t, d.power_w, lw=.8)
    ax[0].set_ylabel("VRAM (GB)"); ax[1].set_ylabel("Power (W)"); ax[1].set_xlabel("Seconds"); save(fig, "F14_training_traces")
    en = [dict(run=pathlib.Path(f).stem, wh=(pd.read_csv(f).power_w.mean() * pd.read_csv(f).t.max() / 3600) if "power_w" in pd.read_csv(f) else None) for f in g]; pd.DataFrame(en).to_csv(TAB / "energy.csv", index=False)
(RES / "T11b_notes.md").write_text("\n".join(notes) or "all inputs found"); print(notes or "done")

import json, glob, pathlib, math, itertools
import numpy as np, pandas as pd, matplotlib; matplotlib.use("Agg"); import matplotlib.pyplot as plt
from scipy.stats import binomtest
from common import ROOT, RES, PACK
FIG = PACK / "figures"; TAB = PACK / "tables"; FIG.mkdir(exist_ok=True); TAB.mkdir(exist_ok=True)
plt.rcParams.update({"font.size": 9, "figure.dpi": 150, "axes.spines.top": False, "axes.spines.right": False})
def save(fig, name): fig.tight_layout(); fig.savefig(FIG / f"{name}.png", dpi=300); fig.savefig(FIG / f"{name}.pdf"); plt.close(fig)
def wilson(k, n, z=1.96):
    if n == 0: return (0, 0)
    p = k / n; d = 1 + z * z / n; c = p + z * z / (2 * n); h = z * math.sqrt(p * (1 - p) / n + z * z / (4 * n * n))
    return ((c - h) / d, (c + h) / d)
notes = []
from common import load_scored  # D34
S = load_scored()
frames = {k: v for k, v in S.items() if "__" not in k and not k.startswith("omain_t")}  # main 653-sample comparison
if frames:
    rows = []
    for name, df in frames.items():
        for opt, g in list(df.groupby("opt")) + [("ALL", df)]:
            k, n = int(g.passed.sum()), len(g); lo, hi = wilson(k, n)
            rows.append(dict(method=name, opt=opt, n=n, passed=k, rate=k / n, ci_lo=lo, ci_hi=hi, compiled=float(g.compiled.mean())))
    T = pd.DataFrame(rows); T.to_csv(TAB / "main_passrate.csv", index=False); open(TAB / "main_passrate.tex", "w").write(T.to_latex(index=False, float_format="%.3f"))
    A = T[T.opt == "ALL"].sort_values("rate")  # one bar per method, 95% Wilson CI
    fig, ax = plt.subplots(figsize=(6, 3.6)); ax.barh(A.method, A.rate, xerr=[A.rate - A.ci_lo, A.ci_hi - A.rate], capsize=2,
        color=["#c0392b" if "omain" in m else "#7f8c8d" for m in A.method])
    for y, (r, k, n) in enumerate(zip(A.ci_hi, A.passed, A.n)): ax.text(r + 0.01, y, f"{k}/{n}", va="center", fontsize=6)
    ax.set_xlabel("Strict re-executability (pass rate, 95% CI)"); ax.set_xlim(0, 1); save(fig, "F1_passrate")
    # repair ablation (D34) and attempt-budget sweep on subset164 (Q4: omain default restricted to the same ids)
    rep = []
    for k in [k for k in frames if k.endswith("+omain_repair")]:
        b = k.replace("+omain_repair", ""); rep.append(dict(baseline=b, n=len(frames[b]), baseline_pass=int(frames[b].passed.sum()),
            failed_repaired=int((~frames[b].passed.astype(bool)).sum()), newly_passing=int(frames[k].passed.sum() - frames[b].passed.sum()),
            combined_pass=int(frames[k].passed.sum()), combined_rate=float(frames[k].passed.mean())))
    pd.DataFrame(rep).to_csv(TAB / "repair_ablation.csv", index=False)
    sub = set((ROOT / "data/subset164.txt").read_text().split()); bud = []
    for k in sorted([k for k in S if k.startswith("omain_t")]) + ["omain"]:
        d = S[k][S[k].id.isin(sub)]; bud.append(dict(run=k if k != "omain" else "omain_default(full run, subset164 ids)", n=len(d), passed=int(d.passed.sum()), rate=float(d.passed.mean())))
    pd.DataFrame(bud).to_csv(TAB / "attempt_budget.csv", index=False)
    # McNemar vs omain
    base = ["omain"] if "omain" in frames else []
    mc = []
    if base:
        o = frames[base[0]].set_index("id").passed
        for k, df in frames.items():
            if k == base[0]: continue
            p = df.set_index("id").passed; ids = o.index.intersection(p.index)
            b = int((o[ids] & ~p[ids]).sum()); c = int((~o[ids] & p[ids]).sum())
            pv = binomtest(b, b + c, 0.5).pvalue if b + c else 1.0
            mc.append(dict(a=base[0], b=k, only_a=b, only_b=c, n=len(ids), p=pv))
        for k in [k for k in frames if k.endswith("+omain_repair")]:  # the repair claim: baseline vs baseline+Omain repair
            b = k.replace("+omain_repair", ""); x, y = frames[b].set_index("id").passed.astype(bool), frames[k].set_index("id").passed.astype(bool)
            only_a, only_b = int((x & ~y).sum()), int((~x & y).sum())
            mc.append(dict(a=b, b=k, only_a=only_a, only_b=only_b, n=len(x), p=binomtest(only_a, only_a + only_b, 0.5).pvalue if only_a + only_b else 1.0))
        pd.DataFrame(mc).to_csv(TAB / "mcnemar.csv", index=False)
else: notes.append("MISSING: *_scored.jsonl")
r = RES / "retrieval.csv"
if r.exists():
    R = pd.read_csv(r)
    for col, name, lab in [("recall10", "F5_recall", "Recall@10"), ("p50_us", "F6_latency", "Latency p50 (us)")]:
        fig, ax = plt.subplots(figsize=(4, 3))
        for m, g in R.groupby("method"): ax.plot(g["size"], g[col], marker="o", label=m)
        ax.set_xscale("log"); ax.set_xlabel("Index size (vectors)"); ax.set_ylabel(lab)
        if col == "p50_us": ax.set_yscale("log")
        ax.legend(fontsize=6); save(fig, name)
    R.to_csv(TAB / "retrieval.csv", index=False)
else: notes.append("MISSING: retrieval.csv")
tr = RES / "training_runs.csv"
if tr.exists():
    D = pd.read_csv(tr); D.describe().to_csv(TAB / "training_summary.csv")
    fig, ax = plt.subplots(figsize=(3.5, 3)); ax.bar(range(len(D)), D["peak_vram_gb"]); ax.set_xlabel("Run"); ax.set_ylabel("Peak VRAM (GB)"); save(fig, "F7_training")
else: notes.append("MISSING: training_runs.csv")
for g in glob.glob(str(RES / "gpu_*.csv")):
    pass
(RES / "T11_notes.md").write_text("\n".join(notes) or "all inputs found")
print("\n".join(notes) or "done")
# T16D fresh whole programs (Omain only, ref mode): strict/lenient per opt level, and Omain's self-check vs the scorer
fs = RES / "omain_fresh_scored.jsonl"
if fs.exists():
    s = pd.read_json(fs, lines=True); c = pd.read_json(RES / "omain_fresh_candidates.jsonl", lines=True).set_index("id")
    s["opt"] = s.id.str[-2:]; s["self_verified"] = s.id.map(c.behavior_verified).fillna(False).astype(bool)
    rows = [dict(opt=o, n=len(g), strict=int(g.passed.sum()), lenient=int(g.lenient.sum()), compiled=int(g.compiled.sum()),
                 self_verified=int(g.self_verified.sum()), self_verified_and_strict=int((g.self_verified & g.passed).sum()),
                 resource_limit=int(g.id.map(c.get("resource_limit", pd.Series(dtype=bool))).fillna(False).astype(bool).sum()))
            for o, g in list(s.groupby("opt")) + [("ALL", s)]]
    pd.DataFrame(rows).to_csv(TAB / "fresh_wholeprogram.csv", index=False)

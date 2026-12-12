"""Downstream retrieval task + quantization ablation (binary->source matching).
Query: embedding of the GHIDRA pseudo-code (or Omain output) of a benchmark function. Target: embedding of its ORIGINAL source,
hidden among N distractor corpus functions. Metric: Hit@1, Hit@10, MRR. Quantizers: fp32, 8-bit, 4-bit, 2-bit; per-dimension vs per-vector min/max.
usage: retrieval_task.py --queries results/ghidra_candidates.jsonl --sizes 1000 10000 50000"""
import argparse, json, csv, numpy as np, requests
from common import ROOT, RES, read_jsonl, BENCH_DIR, seed_all
ap = argparse.ArgumentParser(); ap.add_argument("--queries", required=True); ap.add_argument("--sizes", nargs="+", type=int, default=[1000, 10000, 50000])
ap.add_argument("--model", default="nomic-embed-text"); ap.add_argument("--name", default="ghidra")
a = ap.parse_args(); seed_all()
TRUNC = []  # D36: inputs longer than the embedding model's context are cut (6000, then x0.75 until they fit) (counted, written to the csv name's .notes)
def emb1(t):
    j = requests.post("http://localhost:11434/api/embeddings", json={"model": a.model, "prompt": t}).json()
    n = 6000
    while "embedding" not in j and "context length" in str(j) and n >= 500:  # cut until it fits (6000, 4500, ... chars)
        j = requests.post("http://localhost:11434/api/embeddings", json={"model": a.model, "prompt": t[:n]}).json(); n = int(n * 0.75)
    if n != 6000: TRUNC.append((len(t), int(n / 0.75)))
    return j["embedding"]
def emb(texts, prefix=""):
    return np.array([emb1(prefix + t) for t in texts], dtype=np.float32)
qs = [c for c in read_jsonl(a.queries) if c.get("code", "").strip()][:300]
metas = [json.load(open(BENCH_DIR / c["id"] / "meta.json")) for c in qs]
Q = emb([c["code"] for c in qs]); T = emb([m["func_src"] for m in metas])
corp = [json.loads(l)["code"] for l in open(ROOT / "data/corpus_functions.jsonl")][:max(a.sizes)]
cache = ROOT / f"data/emb_distract_{len(corp)}.npy"
D = np.load(cache) if cache.exists() else emb(corp); np.save(cache, D)
nz = lambda X: X / np.linalg.norm(X, axis=1, keepdims=True)
Q, T, D = nz(Q), nz(T), nz(D)
def quant(X, bits, per_dim, ref):
    L = 2 ** bits - 1; lo = ref.min(0) if per_dim else np.full(X.shape[1], ref.min()); hi = ref.max(0) if per_dim else np.full(X.shape[1], ref.max())
    s = (hi - lo) / L; s[s == 0] = 1; return (np.clip(np.round((X - lo) / s), 0, L) * s + lo).astype(np.float32)
rows = []
for N in a.sizes:
    for scheme in ["fp32"] + [f"{b}bit_{k}" for b in (8, 4, 2) for k in ("perdim", "global")]:
        base = np.vstack([T, D[:N]])
        X = base if scheme == "fp32" else quant(base, int(scheme[0]), scheme.endswith("perdim"), base)
        S = Q @ X.T; ranks = (S > S[np.arange(len(Q)), np.arange(len(Q))][:, None]).sum(1) + 1
        rows.append(dict(source=a.name, size=N, scheme=scheme, hit1=float((ranks == 1).mean()), hit10=float((ranks <= 10).mean()), mrr=float((1 / ranks).mean()), bytes_per_vec=X.shape[1] * (4 if scheme == "fp32" else int(scheme[0]) / 8)))
        print(rows[-1])
with open(RES / f"retrieval_task_{a.name}.csv", "w", newline="") as f:
    w = csv.DictWriter(f, fieldnames=list(rows[0])); w.writeheader(); w.writerows(rows)
(RES / f"retrieval_task_{a.name}.notes").write_text(f"inputs truncated to fit the embedding context: {len(TRUNC)}; (original chars, kept chars) {TRUNC}\n")

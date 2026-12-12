import argparse, json, time, csv, numpy as np, pathlib
from common import ROOT, RES, seed_all
ap = argparse.ArgumentParser(); ap.add_argument("--funcs", default=str(ROOT / "data/corpus_functions.jsonl"))
ap.add_argument("--sizes", nargs="+", type=int, default=[1000, 10000, 50000]); ap.add_argument("--queries", type=int, default=1000)
ap.add_argument("--embed", default="ollama", help="ollama|st"); ap.add_argument("--model", default="nomic-embed-text")
a = ap.parse_args(); seed_all()
funcs = [json.loads(l)["code"] for l in open(a.funcs)]
need = max(a.sizes) + a.queries
assert len(funcs) >= need, f"need {need} functions, have {len(funcs)}"
cache = ROOT / "data" / f"emb_{need}.npy"
def embed(texts):
    if a.embed == "ollama":
        import requests
        out = []
        for t in texts:
            out.append(requests.post("http://localhost:11434/api/embeddings", json={"model": a.model, "prompt": t}).json()["embedding"])
        return np.array(out, dtype=np.float32)
    from sentence_transformers import SentenceTransformer
    return SentenceTransformer(a.model, trust_remote_code=True).encode(texts, batch_size=64, normalize_embeddings=False).astype(np.float32)
if cache.exists(): E = np.load(cache)
else:
    E = embed(funcs[:need]); np.save(cache, E)
E /= np.linalg.norm(E, axis=1, keepdims=True)
Q = E[-a.queries:]; rows = []
def quant4(X, lo, hi):
    s = (hi - lo) / 15.0; s[s == 0] = 1
    return np.clip(np.round((X - lo) / s), 0, 15).astype(np.uint8), s
def pack(q): return (q[:, 0::2] | (q[:, 1::2] << 4)).astype(np.uint8)
def unpack(p):
    q = np.empty((p.shape[0], p.shape[1] * 2), dtype=np.uint8); q[:, 0::2] = p & 15; q[:, 1::2] = p >> 4; return q
for N in a.sizes:
    X = E[:N]; gt = np.argsort(-(Q @ X.T), axis=1)[:, :10]
    def recall(ids): return float(np.mean([len(set(ids[i]) & set(gt[i])) / 10 for i in range(len(Q))]))
    # flat float32
    lat = []
    for q in Q[:200]:
        t = time.perf_counter(); np.argsort(-(X @ q))[:10]; lat.append((time.perf_counter() - t) * 1e6)
    rows.append(dict(size=N, method="flat_fp32", recall10=1.0, p50_us=np.percentile(lat, 50), p95_us=np.percentile(lat, 95), bytes=X.nbytes, build_s=0))
    # 4-bit per-dim scalar quantization, brute force on dequantized values
    t0 = time.perf_counter(); lo, hi = X.min(0), X.max(0); q, s = quant4(X, lo, hi); P = pack(q); build = time.perf_counter() - t0
    lat = []; ids = []
    for qq in Q[:200] if False else Q:
        t = time.perf_counter(); D = unpack(P).astype(np.float32) * s + lo; top = np.argsort(-(D @ qq))[:10]; lat.append((time.perf_counter() - t) * 1e6); ids.append(top)
    rows.append(dict(size=N, method="scalar4bit_ref", recall10=recall(ids), p50_us=np.percentile(lat, 50), p95_us=np.percentile(lat, 95), bytes=P.nbytes + lo.nbytes + s.nbytes, build_s=build))
    try:
        import faiss
        idx = faiss.IndexHNSWFlat(X.shape[1], 32, faiss.METRIC_INNER_PRODUCT); t0 = time.perf_counter(); idx.add(X); b = time.perf_counter() - t0
        lat = []; ids = []
        for qq in Q:
            t = time.perf_counter(); _, top = idx.search(qq[None], 10); lat.append((time.perf_counter() - t) * 1e6); ids.append(top[0])
        rows.append(dict(size=N, method="faiss_hnsw", recall10=recall(ids), p50_us=np.percentile(lat, 50), p95_us=np.percentile(lat, 95), bytes=-1, build_s=b))
    except ImportError: pass
    # TODO(CLI): add the repo's own Turbovec/quantizer as method 'omain_turbovec' using the same X, Q.
    print(N, [r for r in rows if r["size"] == N])
with open(RES / "retrieval.csv", "w", newline="") as f:
    w = csv.DictWriter(f, fieldnames=list(rows[0].keys())); w.writeheader(); w.writerows(rows)

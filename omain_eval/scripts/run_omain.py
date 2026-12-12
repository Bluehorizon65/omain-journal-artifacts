import argparse, multiprocessing as mp
from common import ROOT, read_jsonl, append, done_ids, seed_all, BENCH_DIR, memcap
memcap()  # D33: 6G box, OOMPolicy=continue
from omain_adapter import omain_decompile
# D32: each sample runs in a forked child; the parent kills it if its resident memory passes 4 GB. On 2026-12-09 Omain's own verify loop grew this
# process to 12 GB on 0068_O2 and the kernel OOM-killed Ollama and the chain. A sample that hits the cap is recorded as a
# failure (resource_limit=True), never retried with a different setting.
CAP = 4 * 2**30
ap = argparse.ArgumentParser(); ap.add_argument("--out", required=True); ap.add_argument("--max-attempts", type=int, default=None)
ap.add_argument("--whole", action="store_true", help="whole-program sets (data/fresh): original bin, candidate = full C incl. main (T16D)")
a = ap.parse_args(); seed_all(); seen = done_ids(a.out)
method = f"omain_t{a.max_attempts if a.max_attempts is not None else 'default'}"


def rss(pid):  # resident memory in bytes, 0 if gone
    try:
        return int(open(f"/proc/{pid}/status").read().split("VmRSS:")[1].split()[0]) * 1024
    except (OSError, IndexError):
        return 0


def child(r, conn):
    try:
        if a.whole:  # whole program with real output: Omain's intended use; scored in ref mode against the original's output
            o = omain_decompile(f'{r["dir"]}/bin', "main", None, a.max_attempts); o["code"] = o["full_code"]
        else:
            o = omain_decompile(f'{r["dir"]}/funconly_bin',  # F3 option B (D31): target function + empty main only
                                r["func_name"], f'{r["dir"]}/asm.txt', a.max_attempts)
        conn.send(dict(id=r["id"], method=method, **o))
    except MemoryError:
        conn.send(dict(id=r["id"], method=method, code="", resource_limit=True, error="MemoryError under 4 GB cap (D32)"))
    except Exception as e:  # noqa: BLE001
        conn.send(dict(id=r["id"], method="omain", code="", unsupported=True, error=repr(e)[:500]))


ctx = mp.get_context("fork")
for r in read_jsonl(BENCH_DIR / "index.jsonl"):
    if r["id"] in seen: continue
    recv, send = ctx.Pipe(duplex=False)
    p = ctx.Process(target=child, args=(r, send)); p.start(); send.close()
    row = None
    while row is None:
        if recv.poll(1):
            try:
                row = recv.recv()
            except EOFError:
                break
        elif rss(p.pid) > CAP:  # runaway memory: kill the worker, record the sample as a failure
            p.kill(); break
        elif not p.is_alive() and not recv.poll(0):
            break
    if row is None:
        row = dict(id=r["id"], method=method, code="", resource_limit=True, error="worker killed above 4 GB RSS (D32)")
    p.join()
    append(a.out, row)

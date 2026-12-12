"""Disk budget (free space must stay > 20 GB): delete one model from the HF cache after its run is scored.
usage: purge_model.py <repo_id> [...]"""
import sys, shutil
from huggingface_hub import scan_cache_dir
info = scan_cache_dir()
revs = [rv.commit_hash for r in info.repos if r.repo_id in sys.argv[1:] for rv in r.revisions]
if revs:
    s = info.delete_revisions(*revs); print("purged", sys.argv[1:], s.expected_freed_size_str); s.execute()
print("free GB", shutil.disk_usage("/").free // 2**30)

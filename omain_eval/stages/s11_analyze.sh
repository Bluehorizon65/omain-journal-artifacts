source "$(dirname "$0")/common.sh"
pip install -q lizard 2>/dev/null || true
$PY/metrics.py || true
$PY/analyze.py
$PY/analyze2.py
$PY/case_studies.py || true

#!/usr/bin/env bash
# Software-quality evidence for SoftwareX-type journals. Run from repo root. Writes results/software_quality.md
O=omain_eval/results/software_quality.md; echo "# Software quality report ($(date -I))" > $O
echo "## Size"; (command -v cloc >/dev/null && cloc --exclude-dir=.venv,omain_eval,data,node_modules . || (find . -name '*.py' -not -path './omain_eval/*' -not -path './.venv/*' -not -path './env/*' -not -path './workspace/*' -not -path './data/*' -not -path '*/node_modules/*' | xargs wc -l | tail -1)) | tee -a $O
echo "## Files present" | tee -a $O; for f in README.md LICENSE CITATION.cff requirements.txt requirements.lock pyproject.toml Dockerfile Makefile CHANGELOG.md; do [ -f $f ] && echo "- $f: yes" || echo "- $f: MISSING"; done | tee -a $O
# Omain's only test is test_end_to_end.py (an end-to-end script); run on 5 inputs in s10 -> results/package_smoke.csv.
# Collecting the whole repo also picks up omain_eval scripts and workspace/ job copies, which is wrong (2026-12-10 run).
echo "## Tests" | tee -a $O; (python -m pytest -q --co test_end_to_end.py 2>&1 | tail -8; echo "end-to-end results (s10):"; cat omain_eval/results/package_smoke.csv) | tee -a $O
echo "## Clean install test (fresh venv, no GPU packages assumed)" | tee -a $O
free=$(df -BG --output=avail / | tail -1 | tr -dc 0-9)
if [ "$free" -lt 35 ]; then echo "full clean install SKIPPED: $free GB free, needs ~15 GB above the 20 GB floor. Dependency-resolution check instead (fresh venv, pip --dry-run, nothing installed):" | tee -a $O
  rm -rf /tmp/cleanvenv && /usr/bin/python3 -m venv /tmp/cleanvenv && (/tmp/cleanvenv/bin/pip install -q --dry-run -r requirements.txt 2>&1 | tail -5; echo "resolution exit=${PIPESTATUS[0]}") | tee -a $O; rm -rf /tmp/cleanvenv
else rm -rf /tmp/cleanvenv && /usr/bin/python3 -m venv /tmp/cleanvenv && (/tmp/cleanvenv/bin/pip install -q -r requirements.txt 2>&1 | tail -5; echo "exit=$?") | tee -a $O; rm -rf /tmp/cleanvenv; fi
echo "## Lint" | tee -a $O; (python -m ruff check . --statistics --exclude omain_eval,workspace,env,data,.venv,node_modules 2>&1) | tail -15 | tee -a $O
echo "## Entry points / CLI help" | tee -a $O   # CLI: add the repo's real --help commands here
echo "## Hardware requirements measured (from results/training_runs.csv, hwcap.csv)" | tee -a $O

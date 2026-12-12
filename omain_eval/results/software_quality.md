# Software quality report (2026-12-10)
  62501 total
## Files present
- README.md: yes
- LICENSE: MISSING
- CITATION.cff: MISSING
- requirements.txt: yes
- requirements.lock: MISSING
- pyproject.toml: MISSING
- Dockerfile: MISSING
- Makefile: MISSING
- CHANGELOG.md: MISSING
## Tests
  $REPO/env/lib/python3.12/site-packages/anyio/pytest_plugin.py:14: PytestRemovedIn10Warning: _pytest.python.CallSpec2 has been renamed to CallSpec.
  The CallSpec2 alias will be removed in pytest 10.
  Update imports to use CallSpec instead.
  See https://docs.pytest.org/en/stable/deprecations.html#callspec2-renamed
    from _pytest.python import CallSpec2

-- Docs: https://docs.pytest.org/en/stable/how-to/capture-warnings.html
no tests collected in 0.05s
end-to-end results (s10):
input,build_ok,serve_ok,seconds,e2e_checks_failed,notes
fibonacci,1,1,163,2,"  ✗ PDF upload parsed ([])|  ✗ web knowledge acquired: ['text']|"
bubble_sort,1,1,155,2,"  ✗ PDF upload parsed ([])|  ✗ web knowledge acquired: ['text']|"
calculator,1,1,176,2,"  ✗ PDF upload parsed ([])|  ✗ web knowledge acquired: ['text']|"
prime_checker,1,1,149,2,"  ✗ PDF upload parsed ([])|  ✗ web knowledge acquired: ['text']|"
string_reverse,1,1,157,2,"  ✗ PDF upload parsed ([])|  ✗ web knowledge acquired: ['text']|"
## Clean install test (fresh venv, no GPU packages assumed)
full clean install SKIPPED: 27 GB free, needs ~15 GB above the 20 GB floor. Dependency-resolution check instead (fresh venv, pip --dry-run, nothing installed):
resolution exit=0
## Lint
  2	F821    	[ ] undefined-name
  1	ASYNC220	[ ] create-subprocess-in-async-function
  1	FURB122 	[*] for-loop-writes
  1	B023    	[ ] function-uses-loop-variable
  1	SIM118  	[ ] in-dict-keys
  1	PYI034  	[ ] non-self-return-type
  1	F811    	[*] redefined-while-unused
  1	ASYNC221	[ ] run-process-in-async-function
  1	B026    	[ ] star-arg-unpacking-after-keyword-arg
  1	UP041   	[*] timeout-error-alias
  1	S112    	[ ] try-except-continue
  1	RUF022  	[*] unsorted-dunder-all
  1	F841    	[ ] unused-variable
Found 395 errors.
[*] 278 fixable with `--fix` (17 unsafe fixes available with `--fix --unsafe-fixes`).
## Entry points / CLI help
## Hardware requirements measured (from results/training_runs.csv, hwcap.csv)

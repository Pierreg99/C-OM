# Handover / Betriebsübergabe
Maintainer responsibility: repository owner or designated reviewer. Source baseline: `aee006eb7193b64bcbe868b2cc609ccaea42c611`; last tested source: `fc5de72015025e327f9a86382e70f863080d7783`. Review documentation PR before merging. See [handoff](HANDOFF.md) for the next scoped engineering task.
## Runbook / Betrieb
Prerequisites and optional toolchains: [Quickstart](QUICKSTART.md).
```sh
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
python3 -m unittest discover -s tests -p 'test_*.py'
node --test tests/studio.test.cjs
```
For Linux managed ABI, graphics and sanitizers use the reproducible steps in the [CI workflow](../.github/workflows/ci.yml). Open Studio locally; it does not execute programs.
## Recovery / Wiederherstellung
Record exact SHA and failing job, preserve logs, reproduce on an isolated branch, revert only the faulty commit if necessary, rerun affected tests and full regression. Do not force-push or merge without review.
## Known gaps / Bekannte Grenzen
[Progress](PROGRESS.md) and [Plan](PLAN.md) describe all open gates. GPU hardware, mobile targets, rendering, native debugger and distribution remain unverified; no automatic production service exists.
## Maintenance cycle
When evidence changes, update the roadmap checkboxes, progress snapshot, README summary and progress CTA together. Archive evidence with run and job links; do not overwrite historical results. Review license and dependency pins before release.

## Wave 05 operations
C concurrency and benchmark targets are registered with CTest. For release timing use [benchmark protocol](BENCHMARK.md). Do not compare sanitizer/debug timings to release data. On failure check thread creation/join, mutex operations and checksum before timing analysis.

Wave 05 observed: [run](https://github.com/Pierreg99/C-OM/actions/runs/49884074553), 5/8 successful jobs at inspection. Linux and sanitizer logs verified the two new programs; the full three-platform gate is not yet demonstrated. Keep 018 and 020 open. Maintain benchmark results as dated measurements; do not overwrite historical values. Next: [handoff](HANDOFF.md).

## Wave 06 operations
[Wave 06 scope and commands](WAVE06.md). Wave 05 platform gates 018/020 accepted via [full CI](https://github.com/Pierreg99/C-OM/actions/runs/49884074553). Managed checksum is FNV-1a, not cryptographic. Browser tests use local loopback only; package/browser installation requires ordinary public dependencies, no paid provider. Keep all existing tests.

Wave 06 observed: 168 additional managed cases passed. Browser runner pinned to Ubuntu 24.04 after unsupported OS failure. Browser job completed without verified four-test success; keep gates open. See [current progress](PROGRESS.md) and [handoff](HANDOFF.md).

# Progress / Fortschritt
Snapshot: 2026-12-16 · Wave 06. Baseline main `bcd59d62adabf856692906197143c32398af3b8a`. Wave 05 [run 49884074553](https://github.com/Pierreg99/C-OM/actions/runs/49884074553) passed 8/8 jobs and verified 018/020 across all three platforms plus sanitizers.
## 77 / 100
77 scoped phases accepted, 23 open. Documentation/configuration and runtime gates are counted together, not product readiness. [Canonical roadmap](ROADMAP.md).
| Wave | Accepted | Total |
|---|---:|---:|
| 1 | 10 | 10 |
| 2 | 10 | 10 |
| 3 | 10 | 10 |
| 4 | 8 | 10 |
| 5 | 3 | 10 |
| 6 | 6 | 10 |
| 7 | 10 | 10 |
| 8 | 3 | 10 |
| 9 | 10 | 10 |
| 10 | 7 | 10 |
## Current CI evidence
Managed source `4581aedb747c9d91acf42b984c6b34c5999ea5a1`: [job 153849388677](https://github.com/Pierreg99/C-OM/actions/runs/49918175476/job/153849388677) passed original smoke and 168 additional oracle cases; close 040 in behavioral coverage scope, not percentage line coverage. Initial browser job failed during installation on Ubuntu 26.04, not during tests. Fixed browser runner to Ubuntu 24.04 in `2257ec4f6975e56d51fd148fc9b2781a7cbb109e`.
[Corrected run 49918332356](https://github.com/Pierreg99/C-OM/actions/runs/49918332356): 6/9 jobs successful at inspection.
| Job | Status | Source |
|---|---|---|
| apple | queued | [Job](https://github.com/Pierreg99/C-OM/actions/runs/49918332356/job/153849946122) |
| native (macos-latest) | queued | [Job](https://github.com/Pierreg99/C-OM/actions/runs/49918332356/job/153849946660) |
| graphics | success | [Job](https://github.com/Pierreg99/C-OM/actions/runs/49918332356/job/153849946703) |
| browser | failure | [Job](https://github.com/Pierreg99/C-OM/actions/runs/49918332356/job/153849946729) |
| managed | success | [Job](https://github.com/Pierreg99/C-OM/actions/runs/49918332356/job/153849946772) |
| native (ubuntu-latest) | success | [Job](https://github.com/Pierreg99/C-OM/actions/runs/49918332356/job/153849946788) |
| native (windows-latest) | success | [Job](https://github.com/Pierreg99/C-OM/actions/runs/49918332356/job/153849946801) |
| compiler | success | [Job](https://github.com/Pierreg99/C-OM/actions/runs/49918332356/job/153849946862) |
| sanitizers | success | [Job](https://github.com/Pierreg99/C-OM/actions/runs/49918332356/job/153849947004) |
Browser job completed without verified four-test success; keep gates open. Keep 073–078 open.
## Prior evidence
Wave 05: 33 native/SDK checks across 3 platforms, 10 sanitizer CTests, 12 Python and 3 Node tests, 2000 fuzz runs. Release benchmark median 1.624 ns/op, see [BENCHMARK.md](BENCHMARK.md).
### Wave 04 evidence
[Run 49448381618](https://github.com/Pierreg99/C-OM/actions/runs/49448381618): all eight jobs successful.
| Job | Observed |
|---|---|
| Linux, Windows, macOS native | 8 native + 1 installed SDK consumer each = 27 checks |
| Sanitizers | 8 CTest checks; 2000 libFuzzer runs, coverage counter 31 |
| Compiler | 12 Python + 3 Node tests, C emission and TCP loopback |
| Managed | Linux P/Invoke and cancellation; backend and C## smoke |
| Graphics | 3 SPIR-V modules validated; CPU OpenCL 5/5 outputs equal 42 |
| Apple | Objective-C/Objective-C++ job success |
50 individually counted test executions; fuzz iterations and other smoke checks are separate. No claim of comprehensive coverage.
## Grenzen / Limits
Physical CUDA/GPU, rendering, mobile devices, Windows/macOS managed ABI, browser E2E, full native debugger, dependency audit and release remain unverified. See [verification](VERIFICATION.md) and [plan](PLAN.md).

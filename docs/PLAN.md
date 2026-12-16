# Plan / Umsetzungsplan
Prioritized queue for all 27 open phases at Wave 04. [Roadmap](ROADMAP.md) is canonical; [Progress](PROGRESS.md) is the evidence snapshot. Planned work is not completed work.
## Execution order / Reihenfolge
A and the toolchain inventory in B may proceed independently; C depends on stable SDK contracts, D depends on A–C. At most two engineering tasks at a time; stop on failed regression, missing device, cost approval or ambiguous permission. No unapproved paid APIs, merges or production releases.
### A — Native and managed / native und verwaltete Grundlagen
Owner: designated maintainer / scoped specialist role. Acceptance: C concurrency module, reproducible benchmark metadata, expanded managed tests.

- [ ] 018 — Concurrency module
- [ ] 020 — C benchmark suite
- [ ] 030 — Native performance report
- [ ] 040 — Managed test coverage

### B — Specialist toolchains and devices / Spezialplattformen
Owner: designated maintainer / scoped specialist role. Acceptance: Pin toolchains; CPU tests before authorized device runs. No paid GPU/device access without approval.

- [ ] 044 — C++/CLI sample
- [ ] 045 — D sample
- [ ] 046 — C3 sample
- [ ] 047 — C2 compiler setup
- [ ] 048 — Physical GPIO validation
- [ ] 049 — Android NDK integration
- [ ] 050 — Apple device validation
- [ ] 051 — CUDA kernel
- [ ] 056 — Cg research track
- [ ] 059 — CUDA device run
- [ ] 060 — GPU performance evidence

### C — Studio and clients / Studio und Clients
Owner: designated maintainer / scoped specialist role. Acceptance: Browser E2E, accessibility, actual clipboard behavior and explicit native debugger boundary; desktop/mobile builds require target toolchains.

- [ ] 038 — Desktop client
- [ ] 039 — MAUI mobile client
- [ ] 073 — Studio page
- [ ] 074 — Engineering catalog
- [ ] 075 — Search filter
- [ ] 076 — Compiler command generator
- [ ] 077 — Copy interaction
- [ ] 078 — Browser accessibility tests
- [ ] 079 — Native debugger integration

### D — Supply chain and release / Lieferkette und Release
Owner: designated maintainer / scoped specialist role. Acceptance: Dependency audit, evidence inventory, review. No automatic release or merge.

- [ ] 097 — Dependency pin audit
- [ ] 099 — Collect all test/device evidence
- [ ] 100 — Review and release
## Next bounded wave
A: 018/020 implemented on the Wave 05 feature branch, CI pending; 030 consumes measured release benchmark logs. 040 expands managed tests after these gates. See [benchmark protocol](BENCHMARK.md). No invented performance numbers. Handoff: [HANDOFF.md](HANDOFF.md).

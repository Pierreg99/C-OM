# Handoff / Aufgabenübergabe
| Field | Contract |
|---|---|
| Task ID | C-OM-W05-NATIVE |
| Goal / Ziel | C concurrency and benchmark foundation (018, 020), then 030/040 |
| Source ref | `62aa235a64e8d05757f0bda78f66dcdcc8f13be1` (main baseline before docs patch) |
| Tested source | `fc5de72015025e327f9a86382e70f863080d7783` |
| Target ref | `feature/c-om-native-wave5` — code branch pinned to reviewed main |
| Owner | Maintainer; ASTRA and NATIVE roles as documented, not running agents |
| Allowed paths | engineering/, tests/, CMakeLists.txt, SDK if required, .github/workflows/ci.yml, docs/, masterclass/ |
| Constraints | Max two tasks, preserve regression suite, no paid API or unchecked merge |
| Acceptance | C17 thread exercise passes supported runner tests; bounded benchmark includes toolchain/OS/sample count; no fabricated measurements |
| Evidence | [Wave 04 CI](https://github.com/Pierreg99/C-OM/actions/runs/49448381618), [Progress](PROGRESS.md), [Verification](VERIFICATION.md) |
| Status | IMPLEMENTED; acceptance pending CI. See [benchmark protocol](BENCHMARK.md). |
| Rollback | Revert next wave's isolated commit on its feature branch; never force-push main |
| Next owner | Maintainer assigns scoped native specialist |
DE: Vor Arbeitsbeginn HEAD und CI erneut prüfen. Fehlende Tools als BLOCKED/NOT_RUN dokumentieren. EN: Recheck HEAD and CI before implementation; label unavailable tools BLOCKED/NOT_RUN.

<p align="center"><img src="assets/banners/hero.svg" alt="C-OM — CFamilyLab engineering laboratory" width="100%"></p>

# C-OM / CryoPG CFamilyLab
[![CFamily CI](https://github.com/Pierreg99/C-OM/actions/workflows/ci.yml/badge.svg)](https://github.com/Pierreg99/C-OM/actions/workflows/ci.yml)

<p align="center">
<a href="docs/QUICKSTART.md"><img src="assets/cta/start.svg" alt="START — Einstieg / Quickstart" width="228"></a>
<a href="docs/ROADMAP.md"><img src="assets/cta/roadmap.svg" alt="ROADMAP — 100 Phasen / phases" width="228"></a>
<a href="docs/PLAN.md"><img src="assets/cta/plan.svg" alt="PLAN — Prioritäten / priorities" width="228"></a>
</p>

<p align="center">
<a href="docs/PROGRESS.md"><img src="assets/cta/progress.svg" alt="PROGRESS — 77 / 100 · Wave 06" width="228"></a>
<a href="docs/VERIFICATION.md"><img src="assets/cta/evidence.svg" alt="EVIDENCE — CI / Prüfnachweise" width="228"></a>
<a href="docs/HANDOFF.md"><img src="assets/cta/handoff.svg" alt="HANDOFF — Nächster Auftrag / task" width="228"></a>
</p>

<p align="center">
<a href="docs/HANDOVER.md"><img src="assets/cta/handover.svg" alt="HANDOVER — Betrieb / maintenance" width="228"></a>
<a href="masterclass/de/README.md"><img src="assets/cta/de.svg" alt="MASTERCLASS DE — Lernen / Deutsch" width="228"></a>
<a href="masterclass/en/README.md"><img src="assets/cta/en.svg" alt="MASTERCLASS EN — Learn / English" width="228"></a>
</p>

**Text navigation / Textnavigation:** [START](docs/QUICKSTART.md) · [ROADMAP](docs/ROADMAP.md) · [PLAN](docs/PLAN.md) · [PROGRESS](docs/PROGRESS.md) · [EVIDENCE](docs/VERIFICATION.md) · [HANDOFF](docs/HANDOFF.md) · [HANDOVER](docs/HANDOVER.md) · [MASTERCLASS DE](masterclass/de/README.md) · [MASTERCLASS EN](masterclass/en/README.md)

## Progress / Fortschritt
**77/100 scoped roadmap gates accepted · 23 open** — Wave 06 snapshot; 168 managed cases passed, [corrected CI 6/9 jobs passed at inspection](https://github.com/Pierreg99/C-OM/actions/runs/49918332356). Includes documentation and configuration gates, not just runtime tests. The snapshot is static, not live. [Full progress and limits](docs/PROGRESS.md).

**DE:** Ein offenes Entwicklungslabor für C, C++, C#, verwandte Sprachen, native SDKs und experimentelle Compiler. Startversion mit Lernbeispielen; kein fertiges Produktions-SDK oder vollständiges IDE-System.

**EN:** An engineering lab for C, C++, C#, related languages, native SDKs and experimental compilers. Starter examples, not a production-ready SDK or full IDE.

## Engineering cockpit
| Domain | Source | Current scope |
|---|---|---|
| System Engineering | [Open](sdk/src/cfamily.c) | C SDK, checked arithmetic and CMake |
| Embedded Engineering | [Open](languages/embedded-c/main.c) | Host tick/LED simulation (no real hardware) |
| Game Engineering | [Open](engineering/ecs/world.hpp) | Fixed-capacity generational ECS and movement system |
| Desktop Engineering | [Open](studios/index.html) | Offline browser-based Studio; no native desktop shell |
| Mobile Engineering | [Open](sdk/include/cfamily.h) | Portable C ABI; Android/iOS device integration planned |
| AI Engineering | [Open](engineering/examples.cpp) | Tiny linear classifier inference and CUDA smoke example |
| Backend Engineering | [Open](engineering/backend/Program.cs) | ASP.NET health and checked-add API |
| Network Engineering | [Open](engineering/network/loopback.py) | Loopback TCP request/reply with timeout |
| Security Engineering | [Open](tests/fuzz_sdk.c) | ASan/UBSan and bounded native libFuzzer checks |
| Graphics Engineering | [Open](languages/opencl/host.c) | OpenCL CPU execution and GLSL/HLSL SPIR-V validation |
| Compiler Engineering | [Open](experimental/compiler.py) | Bounded C+ and C## transpiler |
| DevOps Engineering | [Open](.github/workflows/ci.yml) | Cross-platform CI and CMake installation |
## Languages and research
[C](languages/c/main.c) · [C++](languages/cpp/main.cpp) · [C#](languages/csharp/) · [Objective-C](languages/objective-c/) · [Objective-C++](languages/objective-cpp/) · [Embedded C](languages/embedded-c/) · [CUDA](languages/cuda/) · [OpenCL C](languages/opencl/) · [C++/CLI](languages/cpp-cli/) · [D](languages/d/) · [C3](languages/c3/) · [C2 research](languages/c2/) · [Cg archive](languages/cg/) · [C+ and C##](experimental/) · [Shaders](shaders/)

## Start here
[Build and run](docs/QUICKSTART.md) · [Architecture](docs/ARCHITECTURE.md) · [Studio source](studios/index.html) (open locally) · [Agent profiles](agents/README.md) · [100 phases](docs/ROADMAP.md)

C+ and C## are project-defined educational dialects, not official language standards. Hardware, specialist toolchains and production integration are not verified. See GitHub Actions for actual test status.

## Native Wave 05 / Native Grundlagen
[C concurrency](engineering/concurrency.c) · [Benchmark protocol](docs/BENCHMARK.md). Measured benchmark report: 1.624 ns/op median (Linux Release, five samples). Cross-platform concurrency and benchmark acceptance confirmed.

## Managed SDK & Studio Wave 06
[Managed SDK](sdk/managed/NativeArithmetic.cs) · [Browser E2E](tests/browser/studio.e2e.cjs) · [Wave 06 scope](docs/WAVE06.md). Managed behavioral checks accepted. Browser acceptance pending.

## Maintenance / Betrieb
[Development plan](docs/PLAN.md) · [Task handoff](docs/HANDOFF.md) · [Operational handover](docs/HANDOVER.md) · [Evidence ledger](docs/VERIFICATION.md). No automatic execution or deployment is triggered by documentation links.

## License / Lizenz
No license is asserted here. Check repository licensing before redistribution; public visibility alone is not a license.

[Documentation audit](docs/README-AUDIT.md)

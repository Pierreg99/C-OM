<p align="center"><img src="assets/banners/hero.svg" alt="CryoPG CFamilyLab" width="100%"></p>

<p align="center">
<a href="docs/QUICKSTART.md"><img src="assets/cta/start.svg" alt="Quickstart"></a>
<a href="masterclass/de/README.md"><img src="assets/cta/de.svg" alt="Masterclass DE"></a>
<a href="masterclass/en/README.md"><img src="assets/cta/en.svg" alt="Masterclass EN"></a>
<a href="docs/ROADMAP.md"><img src="assets/cta/roadmap.svg" alt="100-phase roadmap"></a>
</p>

# CryoPG CFamilyLab
[![CFamily CI](https://github.com/Pierreg99/CryoPG-CFamilyLab/actions/workflows/ci.yml/badge.svg)](https://github.com/Pierreg99/CryoPG-CFamilyLab/actions/workflows/ci.yml)

**DE:** Ein offenes Entwicklungslabor für C, C++, C#, verwandte Sprachen, native SDKs und experimentelle Compiler. Startversion mit Lernbeispielen; kein fertiges Produktions-SDK oder vollständiges IDE-System.

**EN:** An engineering lab for C, C++, C#, related languages, native SDKs and experimental compilers. Starter examples, not a production-ready SDK or full IDE.

## Engineering cockpit
| Domain | Source | Current scope |
|---|---|---|
| System Engineering | [Open](sdk/src/cfamily.c) | C SDK, checked arithmetic and CMake |
| Embedded Engineering | [Open](languages/embedded-c/main.c) | Host tick/LED simulation (no real hardware) |
| Game Engineering | [Open](engineering/examples.cpp) | Fixed-step motion and collision example |
| Desktop Engineering | [Open](studios/index.html) | Offline browser-based Studio; no native desktop shell |
| Mobile Engineering | [Open](sdk/include/cfamily.h) | Portable C ABI; Android/iOS device integration planned |
| AI Engineering | [Open](engineering/examples.cpp) | Tiny linear classifier inference and CUDA smoke example |
| Backend Engineering | [Open](engineering/backend/Program.cs) | ASP.NET health and checked-add API |
| Network Engineering | [Open](engineering/network/loopback.py) | Loopback TCP request/reply with timeout |
| Security Engineering | [Open](tests/test_compiler.py) | Bounds and overflow checks; negative compiler tests |
| Graphics Engineering | [Open](shaders/triangle.vert) | GLSL triangle and HLSL pixel shader |
| Compiler Engineering | [Open](experimental/compiler.py) | Bounded C+ and C## transpiler |
| DevOps Engineering | [Open](.github/workflows/ci.yml) | Cross-platform CI and CMake installation |
## Languages and research
[C](languages/c/main.c) · [C++](languages/cpp/main.cpp) · [C#](languages/csharp/) · [Objective-C](languages/objective-c/) · [Objective-C++](languages/objective-cpp/) · [Embedded C](languages/embedded-c/) · [CUDA](languages/cuda/) · [OpenCL C](languages/opencl/) · [C++/CLI](languages/cpp-cli/) · [D](languages/d/) · [C3](languages/c3/) · [C2 research](languages/c2/) · [Cg archive](languages/cg/) · [C+ and C##](experimental/) · [Shaders](shaders/)

## Start here
[Build and run](docs/QUICKSTART.md) · [Architecture](docs/ARCHITECTURE.md) · [Studio source](studios/index.html) (open locally) · [Agent profiles](agents/README.md) · [100 phases](docs/ROADMAP.md)

C+ and C## are project-defined educational dialects, not official language standards. Hardware, specialist toolchains and production integration are not verified. See GitHub Actions for actual test status.

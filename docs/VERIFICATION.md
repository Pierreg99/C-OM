# Evidence ledger — wave 2
Baseline commit d54f71d05a40816e9d34904e8ad451b39ff74e63 merged in 6aae2a8963c027d87b1046029c29f8803faf8ff5. [Original run](https://github.com/Pierreg99/C-OM/actions/runs/49394878036): native Ubuntu and Windows, managed and compiler jobs successful; macOS and Apple jobs queued at inspection.

## Baseline acceptance evidence for the 49 checked phases
| Phase IDs | Evidence |
|---|---|
| 001–002 | Main revision and feature branch in PR #1 |
| 003–006, 008 | CMakeLists.txt, SDK header; successful native jobs |
| 007, 009 | .gitignore and docs/ARCHITECTURE.md |
| 011–015 | C example, SDK implementation, native CTest assertions; native jobs |
| 021–024 | C++ sample, ABI integration, engineering example; native jobs |
| 031–035 | C# project and backend smoke; managed job |
| 043 | Host embedded simulation; native jobs |
| 061–068 | Experimental compiler docs, Python AST implementation, output backends and unit tests; compiler and managed jobs |
| 071–072 | SDK header and install step; native jobs |
| 081–089 | DE/EN indices and domain starter lessons, agent contracts, AGENTS.md, SVG hero, icon and CTA files |
| 091–094 | CI YAML job definitions (configuration only; not all jobs completed) |
| 095–096 | Loopback and Studio syntax steps; compiler job |

## New acceptance evidence
Tested code commit: 6b21e3c70e72f88ff295d3c90875111bc0686962.
Initial run [49395960248](https://github.com/Pierreg99/C-OM/actions/runs/49395960248) failed before jobs because of malformed workflow text. Corrected in tested commit.
Corrected [run 49396065200](https://github.com/Pierreg99/C-OM/actions/runs/49396065200), observed job logs:
- [Compiler](https://github.com/Pierreg99/C-OM/actions/runs/49396065200/job/152032876127): 10 Python tests, emitted C programs built with -Werror and exact output assertions, TCP loopback, Node syntax and 3 Node tests, all passed.
- [Managed](https://github.com/Pierreg99/C-OM/actions/runs/49396065200/job/152032875495): completed successfully, including old and typed C## compilation/output checks and backend smoke.
- [Windows](https://github.com/Pierreg99/C-OM/actions/runs/49396065200/job/152032875927) and [Ubuntu](https://github.com/Pierreg99/C-OM/actions/runs/49396065200/job/152032876492): each 5/5 native CTests and 1/1 installed SDK consumer test, successful.
- Native macOS and Apple queued; not credited as passed.
- CI warns that checkout@v4 and setup-dotnet@v4 target deprecated Node.js 20; dependency pin/update audit remains open.

| Phase | Result | Acceptance |
|---|---|---|
| 069 | VERIFIED | Typed immutable i32 declarations, both emitted programs compiled and exact output asserted |
| 070 | VERIFIED | Typed IR and source line diagnostics exercised by Python unit tests |
| 080 | PARTIAL | CMake package/consumer verified on Linux and Windows; macOS pending |
| 090 | VERIFIED (artifact scope) | Four advanced DE/EN modules with commands and negative exercises; broader translation and curriculum depth still open |
| 075–077 | PARTIAL | Search and template logic tested, browser interaction and clipboard not verified |
| 078–079 | OPEN | Browser accessibility and native debugger not implemented |
| 097–100 | OPEN | Dependency audit, fuzzing, device evidence and release review |

52 checked, 48 open. Checked phases include configuration/documentation artifacts, not exclusively executable tests. The docs-only evidence commit points back to the exact tested code revision; no claim that its own CI completed.

## Wave 3 — baseline revalidation
PR #2 merged into 94eaaf9db582fc2b64f77330a83360e5b14043af. Push run [49396330346](https://github.com/Pierreg99/C-OM/actions/runs/49396330346) for 045f4d6ca9cf38c4b1ded65a7c6f9cb6b6e59cad passed all six jobs. macOS [native job](https://github.com/Pierreg99/C-OM/actions/runs/49396330346/job/152033818811) logs confirm 5/5 native and 1/1 SDK consumer tests. [Apple job](https://github.com/Pierreg99/C-OM/actions/runs/49396330346/job/152033818963) logs show Objective-C and Objective-C++ each output 42. PR run 49396335836 had five successful jobs and cancelled Apple; this does not invalidate the successful push run on the same head.
Close 010 (matrix), 041/042 (Apple examples), 080 (installed SDK package on three platforms). 56/100 checked, 44 open before new runtime gates.

### New implementation gates
016/017: c_memory_file tests zero/overflow allocation, zero initialization, binary file round-trip and EOF; all native runners must pass.
025/026/027: cpp_native tests exception-path RAII, generic algorithms, and joined atomic threads; all native runners must pass.
019: new Clang ASan/UBSan CI must pass. 098 remains partial even after generated tests and sanitizer success: coverage-guided fuzzing remains absent.
No new execution claims until CI results are retrieved. 

## Wave 4 — prior code acceptance
PR #3 remains open, head a0a1d7a946d90fb780836ba9b427a86661ba9516 at audit. [Run 49448098236](https://github.com/Pierreg99/C-OM/actions/runs/49448098236): all seven jobs success. Linux/Windows/macOS logs each confirm seven native tests and one installed consumer; sanitizer logs confirm seven tests; compiler logs show twelve Python and three Node tests. Close 016,017,019,025,026,027. 62 checked, 38 open before new gates.
### Wave 4 acceptance contracts
- 028/029: ECS fixed-capacity generation IDs, stale handle rejection, component reset and deterministic movement; pass CTest and sanitizer on tested platforms.
- 036/037: native C ABI loaded by .NET 8 on Linux; checked arithmetic and cancelled delay must pass. Windows/macOS managed ABI not verified.
- 052/057: compile OpenCL kernel at runtime on an actual CPU OpenCL device, launch eight work items for five elements and check all five outputs. This is not GPU evidence.
- 053/054/055/058: GLSL and HLSL compile to SPIR-V and pass spirv-val; no rendered frame or DirectX execution claimed.
- 098: bounded real Clang libFuzzer run (2000 iterations), ASan/UBSan, arithmetic oracle and existing generated compiler tests. No comprehensive fuzz coverage claim.
- 051/059/060 remain open pending CUDA/GPU hardware, performance measurements.
New code is NOT_RUN until CI evidence is retrieved. No merge requested.

## Wave 04 completion — documentation cockpit audit
Tested code `fc5de72015025e327f9a86382e70f863080d7783`; merged baseline `aee006eb7193b64bcbe868b2cc609ccaea42c611`. [Run 49448381618](https://github.com/Pierreg99/C-OM/actions/runs/49448381618) all 8 jobs passed. Logs confirmed 9/9 native/SDK per OS, 8/8 sanitizer, 12 Python, 3 Node; managed ABI and cancellation message; 3 shader SPIR-V validation commands; OpenCL CPU 5/5 values; libFuzzer completed 2000 runs (cov 31, ft 37).
Close 028/029 (ECS and native test expansion), 036/037 (Linux managed ABI/cancellation scope), 052/057 (CPU OpenCL), 053/054/055/058 (shader compile/validation), 098 (bounded native sanitizer/fuzzer scope). 73 checked, 27 open. No device or exhaustive fuzzing claim. [Progress](PROGRESS.md).

## Wave 05 implementation — baseline and gates
Main `62aa235a64e8d05757f0bda78f66dcdcc8f13be1`: [run 49866338154](https://github.com/Pierreg99/C-OM/actions/runs/49866338154) all eight jobs success. PR #4 run 49866023454 had macOS cancelled; its log returned BlobNotFound, so cancellation root cause is unknown. Later main macOS passed.
018: four C17 workers using POSIX or Win32 mutex/thread APIs, joined, exactly 40,000 synchronized increments; require all three native CI runners and sanitizer.
020: bounded checked-add benchmark, five samples plus warmup, validated checksums, monotonic timer; require native and sanitizer CTest.
030: release benchmark measurement with OS/CPU/toolchain metadata; require actual log and documented timing/limitations.
040: deferred to next wave. 73/100 remain accepted until Wave 05 execution evidence. Historical tests retained; no merge requested.

## Wave 05 observed evidence
Tested code `979528b4d778101613da890504ecbbb7bee834cb`, [run 49884074553](https://github.com/Pierreg99/C-OM/actions/runs/49884074553). 5/8 jobs successful at snapshot.
| Job | Status | Source |
|---|---|---|
| compiler | success | [Job](https://github.com/Pierreg99/C-OM/actions/runs/49884074553/job/153727160764) |
| managed | success | [Job](https://github.com/Pierreg99/C-OM/actions/runs/49884074553/job/153727161463) |
| sanitizers | success | [Job](https://github.com/Pierreg99/C-OM/actions/runs/49884074553/job/153727161464) |
| graphics | success | [Job](https://github.com/Pierreg99/C-OM/actions/runs/49884074553/job/153727161695) |
| native (ubuntu-latest) | success | [Job](https://github.com/Pierreg99/C-OM/actions/runs/49884074553/job/153727161782) |
| apple | queued | [Job](https://github.com/Pierreg99/C-OM/actions/runs/49884074553/job/153727161878) |
| native (macos-latest) | queued | [Job](https://github.com/Pierreg99/C-OM/actions/runs/49884074553/job/153727161971) |
| native (windows-latest) | in_progress | [Job](https://github.com/Pierreg99/C-OM/actions/runs/49884074553/job/153727162120) |
Linux: 10/10 CTest + 1/1 consumer; ASan/UBSan 10/10 and 2000 fuzz runs; compiler 12 Python + 3 Node. Linux and sanitizer logs verified the two new programs; the full three-platform gate is not yet demonstrated. Keep 018 and 020 open.
030: close native performance report on observed Release measurement, see [BENCHMARK.md](BENCHMARK.md). 74/100 accepted, 26 open. The documentation-only follow-up commit has not itself been tested yet.

## Wave 06 baseline revalidation
PR #5 merged to `bcd59d62adabf856692906197143c32398af3b8a`. [Run 49884074553](https://github.com/Pierreg99/C-OM/actions/runs/49884074553) ultimately passed all 8 jobs. [Windows](https://github.com/Pierreg99/C-OM/actions/runs/49884074553/job/153727162120), [macOS](https://github.com/Pierreg99/C-OM/actions/runs/49884074553/job/153727161971), [Linux](https://github.com/Pierreg99/C-OM/actions/runs/49884074553/job/153727161782) each passed 10 CTests including c_concurrency and c_native_bench plus installed SDK consumer. [Sanitizers](https://github.com/Pierreg99/C-OM/actions/runs/49884074553/job/153727161464) 10/10 and 2000 fuzz runs. Close 018 and 020: 76 checked, 24 open. New acceptance contracts in [Wave 06](WAVE06.md); no execution credited yet.

Wave 06 initial browser job [153849388632](https://github.com/Pierreg99/C-OM/actions/runs/49918175476/job/153849388632) failed at dependency installation on Ubuntu 26.04. Pin only browser runner to Ubuntu 24.04; no browser test credit until new evidence.

## Wave 06 observed acceptance
040: [managed job](https://github.com/Pierreg99/C-OM/actions/runs/49918175476/job/153849388677) confirms 168 oracle cases and old smoke at 4581aedb747c9d91acf42b984c6b34c5999ea5a1; managed source unchanged by browser runner fix. No line coverage claim. Browser job completed without verified four-test success; keep gates open. Corrected run https://github.com/Pierreg99/C-OM/actions/runs/49918332356: 6/9 successful at inspection. 77 checked, 23 open. Docs-only evidence commit not independently tested yet.

Corrected browser run 49918332356 executed Chromium: 3/4 tests passed. Catalog links passed before the search assertion; the query compiler legitimately matches the Security Engineering description as well as Compiler Engineering. Fix the test expectation to assert both exact headings, not change search semantics. Clipboard success, simulated denial, and 390px/keyboard checks passed. Full browser gate awaits rerun.

# 100 prioritized phases

Ten ordered waves; dependencies flow from core build to release. Implemented files are not proof of successful execution. Mark phases complete only after their acceptance evidence is observed. Checked phases have baseline artifact or CI evidence (see [verification ledger](VERIFICATION.md)); new runtime changes remain open pending their own CI. A checked configuration phase does not imply hardware support. GPU/device, production IDE and release gates are explicitly open. See [Progress](PROGRESS.md) for the dated snapshot and [Plan](PLAN.md) for the remaining dependencies.

## Wave 1: Repository and baseline
- [x] 001 — Pin main revision
- [x] 002 — Create feature branch
- [x] 003 — Define CMake project
- [x] 004 — Set C17 target
- [x] 005 — Set C++20 target
- [x] 006 — Define SDK C ABI
- [x] 007 — Add ignore rules
- [x] 008 — Add CTest registration
- [x] 009 — Document architecture
- [x] 010 — Verify build matrix

## Wave 2: C engineering
- [x] 011 — C sample program
- [x] 012 — Checked integer arithmetic
- [x] 013 — Byte checksum
- [x] 014 — Overflow tests
- [x] 015 — Null pointer tests
- [x] 016 — Memory allocation module
- [x] 017 — File I/O module
- [ ] 018 — Concurrency module
- [x] 019 — Sanitizer run
- [ ] 020 — C benchmark suite

## Wave 3: C++ engineering
- [x] 021 — C++ sample
- [x] 022 — C ABI integration
- [x] 023 — Fixed-step simulation
- [x] 024 — Linear classifier
- [x] 025 — RAII resource exercise
- [x] 026 — Generic algorithms module
- [x] 027 — Threading module
- [x] 028 — ECS module
- [x] 029 — C++ unit test expansion
- [x] 030 — Native performance report

## Wave 4: C# engineering
- [x] 031 — Console project
- [x] 032 — Checked arithmetic sample
- [x] 033 — ASP.NET health endpoint
- [x] 034 — Checked-add API
- [x] 035 — HTTP smoke script
- [x] 036 — Managed SDK bindings
- [x] 037 — Async cancellation exercise
- [ ] 038 — Desktop client
- [ ] 039 — MAUI mobile client
- [ ] 040 — Managed test coverage

## Wave 5: Platform and embedded
- [x] 041 — Objective-C example
- [x] 042 — Objective-C++ example
- [x] 043 — Embedded tick simulation
- [ ] 044 — C++/CLI sample
- [ ] 045 — D sample
- [ ] 046 — C3 sample
- [ ] 047 — C2 compiler setup
- [ ] 048 — Physical GPIO validation
- [ ] 049 — Android NDK integration
- [ ] 050 — Apple device validation

## Wave 6: GPU and graphics
- [ ] 051 — CUDA kernel
- [x] 052 — OpenCL kernel
- [x] 053 — GLSL vertex shader
- [x] 054 — GLSL fragment shader
- [x] 055 — HLSL pixel shader
- [ ] 056 — Cg research track
- [x] 057 — OpenCL host launcher
- [x] 058 — Shader validation CI
- [ ] 059 — CUDA device run
- [ ] 060 — GPU performance evidence

## Wave 7: Experimental compilers
- [x] 061 — Define C+ statement syntax
- [x] 062 — Define C## statement syntax
- [x] 063 — Implement AST frontend
- [x] 064 — Implement C emitter
- [x] 065 — Implement C# emitter
- [x] 066 — Reject unsupported operators
- [x] 067 — Check overflow and size
- [x] 068 — Add unit tests
- [x] 069 — Extend grammar with typed variables
- [x] 070 — Implement IR and source diagnostics

## Wave 8: SDK and Studio
- [x] 071 — C SDK header
- [x] 072 — SDK installation
- [ ] 073 — Studio page
- [ ] 074 — Engineering catalog
- [ ] 075 — Search filter
- [ ] 076 — Compiler command generator
- [ ] 077 — Copy interaction
- [ ] 078 — Browser accessibility tests
- [ ] 079 — Native debugger integration
- [x] 080 — SDK packaging

## Wave 9: Documentation and agents
- [x] 081 — DE module index
- [x] 082 — EN module index
- [x] 083 — DE twelve domain exercises
- [x] 084 — EN twelve domain exercises
- [x] 085 — Agent role contracts
- [x] 086 — Governance rules
- [x] 087 — Hero SVG
- [x] 088 — CFamily icon
- [x] 089 — CTA SVG assets
- [x] 090 — Deepen bilingual masterclass

## Wave 10: Quality and release
- [x] 091 — Native CI matrix
- [x] 092 — Managed CI job
- [x] 093 — Compiler CI job
- [x] 094 — Apple CI job
- [x] 095 — Loopback smoke
- [x] 096 — Browser syntax check
- [ ] 097 — Dependency pin audit
- [x] 098 — Sanitizers and fuzzing
- [ ] 099 — Collect all test/device evidence
- [ ] 100 — Review and release

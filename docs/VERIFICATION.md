# Evidence ledger — wave 2
Baseline commit: d54f71d05a40816e9d34904e8ad451b39ff74e63, merged in 6aae2a8963c027d87b1046029c29f8803faf8ff5.
Observed GitHub Actions run 49394878036: native Ubuntu and Windows, managed and compiler jobs successful; macOS and Apple jobs queued at inspection. No failed jobs observed. This does not certify the new commit.
## New acceptance gates
- 069: typed declarations, name resolution, overflow and negative tests; emitted C and C# programs must print 42 and -6.
- 070: serialized typed IR and source-line diagnostics; Python tests must pass.
- 080: installed relocatable CMake package and external consumer build/test on supported runners.
- 090: DE/EN advanced compiler and SDK lessons, with real example commands. Full bilingual curriculum remains open.
- Studio: search, bilingual lesson links, fixed compiler command templates; Node tests, browser accessibility review pending.
New run must pass before closing runtime phases. Native debugger, full language, GPU/device, sanitizer/fuzzing and release work remain open.

# Native benchmark / Native Leistungsmessung
Wave 05, phase 020/030. The C executable measures checked addition via the existing C ABI. Five timed samples of 200,000 calls after one warmup, monotonic clock (QPC or CLOCK_MONOTONIC); each sample validates its checksum against an independent arithmetic formula. Median/min/max in ns per operation include loop overhead. No thresholds, no speedup claims, no GPU performance claim.
```sh
cmake -S . -B build-benchmark -DCMAKE_BUILD_TYPE=Release
cmake --build build-benchmark --target c_native_bench --parallel 2
./build-benchmark/c_native_bench
```
For multi-config generators use --config Release and the corresponding executable in the Release subdirectory. Linux CI captures OS/kernel, architecture, CPU model and compiler. Debug and sanitizer CTest runs are correctness checks, not release measurements.
## Observed results
Measured code `979528b4d778101613da890504ecbbb7bee834cb`, [Ubuntu native job](https://github.com/Pierreg99/C-OM/actions/runs/49884074553/job/153727161782), 2026-12-16. Release GCC 15.2.0, Linux 7.0.0-1020-azure x86_64, AMD EPYC 9V74 80-Core Processor, 4 visible CPUs. Five samples: 1.624, 1.837, 1.624, 1.624, 1.671 ns/op; median 1.624, min 1.624, max 1.837. Each checksum 20001300000. One million timed calls; 200,000 additional warmup calls. Hosted runner timings are non-dedicated and variable. This is a measured report (030), not a full platform acceptance or performance guarantee.

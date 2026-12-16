# Native benchmark / Native Leistungsmessung
Wave 05, phase 020/030. The C executable measures checked addition via the existing C ABI. Five timed samples of 200,000 calls after one warmup, monotonic clock (QPC or CLOCK_MONOTONIC); each sample validates its checksum against an independent arithmetic formula. Median/min/max in ns per operation include loop overhead. No thresholds, no speedup claims, no GPU performance claim.
```sh
cmake -S . -B build-benchmark -DCMAKE_BUILD_TYPE=Release
cmake --build build-benchmark --target c_native_bench --parallel 2
./build-benchmark/c_native_bench
```
For multi-config generators use --config Release and the corresponding executable in the Release subdirectory. Linux CI captures OS/kernel, architecture, CPU model and compiler. Debug and sanitizer CTest runs are correctness checks, not release measurements.
## Observed results
NOT_RUN at implementation. Update only from actual logs, including exact commit and job link. Hosted runner timings are non-dedicated and variable.

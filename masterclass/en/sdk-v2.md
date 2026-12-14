
# SDK II: C ABI and packaging

**Goal:** Consume an installed library from an independent CMake project rather than using the source tree.

```sh
cmake -S . -B build
cmake --build build --config Debug
cmake --install build --config Debug --prefix sdk-install
cmake -S tests/sdk-consumer -B consumer-build -DCMAKE_PREFIX_PATH="$PWD/sdk-install"
cmake --build consumer-build --config Debug
ctest --test-dir consumer-build -C Debug --output-on-failure
```
The package exports CFamily::cfamily. cf_mul_i32 widens to int64_t and checks the int32_t range before storing the result. Failure leaves the output unchanged. Test INT32_MIN times -1, null output and multiplication by zero. The consumer must return 42. This installs a static package; no binary distribution is published.

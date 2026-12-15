# Native Engineering III
## C: memory and files
Read [memory_file.c](../../engineering/memory_file.c). Inspect checked allocation size, zero initialization and the binary tmpfile round-trip. Error paths release resources. Expected exit code: 0.
## C++: RAII, templates, threads
Read [cpp_native.cpp](../../engineering/cpp_native.cpp). Observe destructor execution on exceptions, generic sum_of for int and double, and jthread joining on scope exit. The atomic counter must reach exactly 2000.
## Verification
```sh
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```
On Linux with Clang repeat in a fresh build directory with -DCFAMILY_SANITIZE=ON. Sanitizers supplement tests but do not prove complete memory safety.

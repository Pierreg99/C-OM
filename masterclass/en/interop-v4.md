# Interop and graphics IV
Build the C ABI as a shared library for .NET. P/Invoke uses Cdecl and 32-bit integers. Failure returns false and leaves the managed output at zero. The smoke program exercises overflows and asynchronous cancellation.
```sh
cmake -S . -B managed-build -DCFAMILY_MANAGED=ON
cmake --build managed-build --target cfamily_native
LD_LIBRARY_PATH="$PWD/managed-build" dotnet run --project tests/managed-sdk/ManagedSmoke.csproj
```
The ECS uses generations to reject stale entity IDs. The OpenCL host executes on a CPU; shader validation emits SPIR-V, not a rendered scene. The fuzzer checks arithmetic against a 64-bit reference. Physical GPU, Windows/macOS P/Invoke and comprehensive fuzz coverage remain unverified.

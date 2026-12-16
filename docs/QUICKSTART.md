# Quickstart / Schnellstart
Requirements: CMake 3.20+, a C17/C++20 toolchain, Python 3.10+, optional .NET 8 SDK.
```sh
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
python3 -m unittest discover -s tests -p 'test_*.py'
python3 engineering/network/loopback.py
dotnet run --project languages/csharp/CFamily.csproj
```
Open studios/index.html locally in a browser. Install the SDK with cmake --install build --prefix local-sdk (add --config Debug for multi-config generators).
macOS: clang -fobjc-arc -framework Foundation languages/objective-c/main.m -o objc; ./objc
macOS: clang++ -std=c++20 -fobjc-arc -framework Foundation languages/objective-cpp/main.mm -o objcpp; ./objcpp
CUDA: nvcc languages/cuda/main.cu -o cuda_lab; ./cuda_lab (compatible GPU and drivers required).
D: dmd languages/d/main.d -of=d_lab; ./d_lab. C3 and C++/CLI toolchain setup remain unverified. OpenCL host dispatch is available in languages/opencl/host.c; see CI for CPU execution (not physical GPU validation). C2/Cg tracks are research-only.

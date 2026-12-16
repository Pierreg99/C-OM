# Interop und Grafik IV
Die C-ABI kann als Shared Library für .NET gebaut werden. Die P/Invoke-Funktionen verwenden Cdecl und 32-Bit-Integer. Fehler liefern false und lassen den verwalteten Ausgabewert bei 0. Das Beispiel prüft Überläufe und eine abgebrochene asynchrone Operation.
```sh
cmake -S . -B managed-build -DCFAMILY_MANAGED=ON
cmake --build managed-build --target cfamily_native
LD_LIBRARY_PATH="$PWD/managed-build" dotnet run --project tests/managed-sdk/ManagedSmoke.csproj
```
Das ECS-Beispiel nutzt Generationen, um veraltete Entity-IDs abzulehnen. Der OpenCL-Host führt den Kernel auf einer CPU aus; die Shader-Validierung erzeugt SPIR-V, keine gerenderte Szene. Der Fuzzer prüft native Rechenoperationen mit einem 64-Bit-Referenzmodell. Hardware-GPU, Windows/macOS-PInvoke und vollständige Fuzz-Abdeckung sind nicht abgenommen.

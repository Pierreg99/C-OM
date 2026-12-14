
# SDK II: C-ABI und Paketierung

**Ziel:** Eine installierte Bibliothek in einem unabhängigen CMake-Projekt verwenden, ohne auf den Quellbaum zuzugreifen.

```sh
cmake -S . -B build
cmake --build build --config Debug
cmake --install build --config Debug --prefix sdk-install
cmake -S tests/sdk-consumer -B consumer-build -DCMAKE_PREFIX_PATH="$PWD/sdk-install"
cmake --build consumer-build --config Debug
ctest --test-dir consumer-build -C Debug --output-on-failure
```
Die Bibliothek exportiert CFamily::cfamily. cf_mul_i32 multipliziert in int64_t und prüft den int32_t-Bereich vor der Ausgabe. Bei Fehler bleibt der Ausgabewert unverändert. Prüfe INT32_MIN mal -1, Nullzeiger und Multiplikation mit Null. Der Consumer-Test muss 42 liefern. Es wird ein statisches Paket installiert, keine Binärdistribution veröffentlicht.

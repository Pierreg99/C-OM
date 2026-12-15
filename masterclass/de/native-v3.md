# Native Engineering III
## C: Speicher und Dateien
Lies [memory_file.c](../../engineering/memory_file.c). Prüfe die Größenrechnung vor calloc, die Nullinitialisierung und den binären Datei-Rundlauf mit tmpfile. Fehlerpfade schließen Ressourcen. Erwartet: Exit-Code 0.
## C++: RAII, Templates, Threads
Lies [cpp_native.cpp](../../engineering/cpp_native.cpp). Beobachte, wie der Destruktor bei einer Ausnahme aufgerufen wird, wie sum_of für int und double funktioniert und wie jthread beim Verlassen des Blocks beide Threads verbindet. Der atomare Zähler muss exakt 2000 erreichen.
## Prüfung
```sh
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```
Unter Linux mit Clang: wiederhole in einem neuen Build-Verzeichnis mit -DCFAMILY_SANITIZE=ON. Sanitizer ergänzen Tests, beweisen aber keine vollständige Speichersicherheit.

# C+ and C## (CryoPG experimental dialects)
These are project-defined toy languages, not official C or C# standards, not general-purpose compilers. Both accept integer expressions with +, - and *, and statements ending in semicolons. C+ uses print, C## uses say. Each intermediate result must fit the symmetric signed 32-bit range. The Python front-end emits portable C or C# source; a separate toolchain compiles it. No arbitrary Python evaluation.
```sh
python3 experimental/compiler.py cplus experimental/c-plus/answer.cplus answer.c
cc -std=c17 answer.c -o answer
./answer
python3 experimental/compiler.py csharp2 experimental/c-double-sharp/answer.csharp2 Program.cs
```
For C## copy generated Program.cs into an empty .NET 8 console project.

## v2: immutable i32 variables and typed IR
Both dialects accept `let name: i32 = expression;` before output statements. Identifiers must be ASCII letters followed by up to 31 ASCII letters, digits or underscores, and expression references must be valid Python expression identifiers. Variables are immutable and must be declared before use. Unary + and - are supported. Each expression is checked at compile time; no runtime inputs, loops or general-purpose semantics. Diagnostics report the 1-based source line. Target names are generated, not interpolated from user input.
```sh
python3 experimental/compiler.py cplus experimental/c-plus/variables.cplus /tmp/variables.c
python3 experimental/compiler.py cplus experimental/c-plus/variables.cplus /tmp/variables.json --emit-ir
cc -std=c17 -Wall -Wextra -Werror /tmp/variables.c -o /tmp/variables
/tmp/variables
```
Expected output: 42, then -6 on separate lines.

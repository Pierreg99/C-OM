# C+ and C## (CryoPG experimental dialects)
These are project-defined toy languages, not official C or C# standards, not general-purpose compilers. Both accept integer expressions with +, - and *, and statements ending in semicolons. C+ uses print, C## uses say. Each intermediate result must fit the symmetric signed 32-bit range. The Python front-end emits portable C or C# source; a separate toolchain compiles it. No arbitrary Python evaluation.
```sh
python3 experimental/compiler.py cplus experimental/c-plus/answer.cplus answer.c
cc -std=c17 answer.c -o answer
./answer
python3 experimental/compiler.py csharp2 experimental/c-double-sharp/answer.csharp2 Program.cs
```
For C## copy generated Program.cs into an empty .NET 8 console project.


# Compiler engineering II: Types and IR

**Goal:** Understand immutable integer variables, name resolution, type checks and typed intermediate representation.

```text
let base: i32 = 6;
let factor: i32 = 7;
print base * factor;
print -base;
```
For C## replace print with say. Define each variable before use. The compiler checks values at compile time, maps source names to unique target names and emits C or C#.

1. Emit C code using the [compiler guide](../../experimental/README.md).
2. Repeat with --emit-ir; compare types, source lines and computed values.
3. Try an undefined name, a duplicate declaration and an overflow. Each must fail with a source line number.
4. Compile valid C output using -Wall -Wextra -Werror. Expected: 42 and -6.
5. Run python3 -m unittest discover -s tests -p 'test_*.py'.

**Limits:** No general-purpose language standard, loops, runtime input or machine code generation.

"""Educational C+ / C## expression compiler. No eval or shell execution."""
import argparse
import ast
from pathlib import Path

LIMIT = 2**31 - 1
OPS = {ast.Add: ("+", lambda a,b: a+b),
       ast.Sub: ("-", lambda a,b: a-b),
       ast.Mult: ("*", lambda a,b: a*b)}

def expression(node, depth=0):
    if depth > 16:
        raise ValueError("expression nesting limit")
    if isinstance(node, ast.Constant) and type(node.value) is int:
        value, code = node.value, str(node.value)
    elif isinstance(node, ast.BinOp) and type(node.op) in OPS:
        a, left = expression(node.left, depth+1)
        b, right = expression(node.right, depth+1)
        symbol, op = OPS[type(node.op)]
        value, code = op(a,b), f"({left} {symbol} {right})"
    else:
        raise ValueError("only integer literals, +, - and * are supported")
    if not -LIMIT <= value <= LIMIT:
        raise ValueError("signed 32-bit range exceeded")
    return value, code

def compile_source(source, dialect):
    if dialect not in ("cplus", "csharp2"):
        raise ValueError("unknown dialect")
    if len(source) > 4096:
        raise ValueError("source size limit")
    prefix = "print " if dialect == "cplus" else "say "
    lines = [line.strip() for line in source.splitlines() if line.strip()]
    if not 1 <= len(lines) <= 64:
        raise ValueError("expected 1 to 64 statements")
    expressions = []
    for line in lines:
        if not line.startswith(prefix) or not line.endswith(";"):
            raise ValueError(f"expected {prefix}<expression>;")
        try:
            node = ast.parse(line[len(prefix):-1].strip(), mode="eval").body
        except (SyntaxError, RecursionError) as exc:
            raise ValueError("invalid expression") from exc
        expressions.append(expression(node)[1])
    if dialect == "cplus":
        body = "".join(f'    printf("%ld\\n", (long){code});\n' for code in expressions)
        return "#include <stdio.h>\nint main(void) {\n" + body + "    return 0;\n}\n"
    return "".join(f"System.Console.WriteLine({code});\n" for code in expressions)

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("dialect", choices=["cplus","csharp2"])
    parser.add_argument("input", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    try:
        if args.input.resolve() == args.output.resolve():
            raise ValueError("input and output must differ")
        args.output.write_text(compile_source(args.input.read_text(encoding="utf-8"), args.dialect), encoding="utf-8")
    except (OSError, ValueError) as exc:
        parser.exit(1, f"compiler error: {exc}\n")

if __name__ == "__main__":
    main()

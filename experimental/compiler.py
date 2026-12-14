"""Educational C+ / C## expression compiler. No eval or shell execution."""
import argparse
import ast
import json
import re
from pathlib import Path

LIMIT = 2**31 - 1
OPS = {ast.Add: ("+", lambda a,b: a+b),
       ast.Sub: ("-", lambda a,b: a-b),
       ast.Mult: ("*", lambda a,b: a*b)}

def expression(node, depth=0, symbols=None):
    symbols = {} if symbols is None else symbols
    if depth > 16:
        raise ValueError("expression nesting limit")
    if isinstance(node, ast.Constant) and type(node.value) is int:
        value, code = node.value, str(node.value)
    elif isinstance(node, ast.Name) and node.id in symbols:
        value, code = symbols[node.id]
    elif isinstance(node, ast.UnaryOp) and isinstance(node.op, (ast.UAdd, ast.USub)):
        v, operand = expression(node.operand, depth+1, symbols)
        value, code = (v, f"(+{operand})") if isinstance(node.op, ast.UAdd) else (-v, f"(-{operand})")
    elif isinstance(node, ast.BinOp) and type(node.op) in OPS:
        a, left = expression(node.left, depth+1, symbols)
        b, right = expression(node.right, depth+1, symbols)
        symbol, op = OPS[type(node.op)]
        value, code = op(a,b), f"({left} {symbol} {right})"
    else:
        raise ValueError("only integer literals, +, - and * are supported")
    if not -LIMIT <= value <= LIMIT:
        raise ValueError("signed 32-bit range exceeded")
    return value, code

def parse_source(source, dialect):
    """Produce a typed, serializable IR; all expressions are bounded at compile time."""
    if dialect not in ("cplus", "csharp2"):
        raise ValueError("unknown dialect")
    if len(source) > 4096:
        raise ValueError("source size limit")
    prefix = "print " if dialect == "cplus" else "say "
    lines = [(n,line.strip()) for n,line in enumerate(source.splitlines(),1) if line.strip()]
    if not 1 <= len(lines) <= 64:
        raise ValueError("expected 1 to 64 statements")
    symbols, ir = {}, []
    for line_no, line in lines:
        try:
            declaration = re.fullmatch(r"let ([A-Za-z][A-Za-z0-9_]{0,31}):\s*i32\s*=\s*(.+);", line)
            if declaration:
                name, expr = declaration.groups()
                if name in symbols:
                    raise ValueError("duplicate variable: " + name)
            elif line.startswith(prefix) and line.endswith(";"):
                name, expr = None, line[len(prefix):-1]
            else:
                raise ValueError("expected typed let or output statement ending in semicolon")
            node = ast.parse(expr.strip(), mode="eval").body
            value, code = expression(node, symbols=symbols)
            if name is None:
                ir.append({"op":"output","type":"i32","line":line_no,"value":value,"expr":code})
            else:
                target = f"cf_v{len(symbols)}"
                symbols[name] = (value,target)
                ir.append({"op":"let","type":"i32","line":line_no,"name":name,
                           "target":target,"value":value,"expr":code})
        except (ValueError, SyntaxError, RecursionError) as exc:
            detail = "invalid expression" if isinstance(exc, (SyntaxError, RecursionError)) else str(exc)
            raise ValueError(f"line {line_no}: {detail}") from exc
    return ir

def compile_source(source, dialect):
    ir = parse_source(source, dialect)
    body = []
    for item in ir:
        code = item["expr"]
        if item["op"] == "let":
            target = item["target"]
            if dialect == "cplus":
                body.append(f"    const int32_t {target} = {code};\n    (void){target};\n")
            else:
                body.append(f"int {target} = {code};\n_ = {target};\n")
        elif dialect == "cplus":
            body.append(f'    printf("%ld\\n", (long){code});\n')
        else:
            body.append(f"System.Console.WriteLine({code});\n")
    if dialect == "cplus":
        return "#include <stdio.h>\n#include <stdint.h>\nint main(void) {\n" + "".join(body) + "    return 0;\n}\n"
    return "".join(body)

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("dialect", choices=["cplus","csharp2"])
    parser.add_argument("input", type=Path)
    parser.add_argument("output", type=Path)
    parser.add_argument("--emit-ir", action="store_true", help="emit typed JSON IR instead of target source")
    args = parser.parse_args()
    try:
        if args.input.resolve() == args.output.resolve():
            raise ValueError("input and output must differ")
        source = args.input.read_text(encoding="utf-8")
        output = json.dumps(parse_source(source, args.dialect), indent=2) + "\n" if args.emit_ir else compile_source(source, args.dialect)
        args.output.write_text(output, encoding="utf-8")
    except (OSError, ValueError) as exc:
        parser.exit(1, f"compiler error: {exc}\n")

if __name__ == "__main__":
    main()

import unittest
from experimental.compiler import compile_source, parse_source

class TypedCompilerTests(unittest.TestCase):
    def test_ir(self):
        ir = parse_source("let x: i32 = 6;\nlet y: i32 = x * 7;\nprint -y;", "cplus")
        self.assertEqual([x["value"] for x in ir], [6,42,-42])
        self.assertEqual([x["line"] for x in ir], [1,2,3])
        self.assertEqual([x["type"] for x in ir], ["i32"]*3)
    def test_names_are_mangled(self):
        for dialect, command in [("cplus","print"),("csharp2","say")]:
            code=compile_source(f"let int: i32 = 42;\n{command} int;",dialect)
            self.assertIn("cf_v0",code)
            self.assertNotIn("int = ",code)
    def test_diagnostics(self):
        for invalid in ["print missing;", "let x: f32 = 1;", "let x: i32 = 1;\nlet x: i32 = 2;", "let x: i32 = 2147483647;\nprint x + 1;", "print obj.attr;", "print f(1);"]:
            with self.subTest(invalid=invalid), self.assertRaisesRegex(ValueError, r"line [12]:"):
                parse_source(invalid,"cplus")
    def test_unary(self):
        self.assertEqual(parse_source("say -(3*7);","csharp2")[0]["value"],-21)
    def test_reserved_names(self):
        self.assertEqual(parse_source("let class: i32 = 1;\nprint class;".replace("class","class_name"),"cplus")[-1]["value"],1)

if __name__ == "__main__":
    unittest.main()

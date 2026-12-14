import unittest
from experimental.compiler import compile_source

class CompilerTests(unittest.TestCase):
    def test_cplus(self):
        self.assertIn('printf("%ld\\n", (long)(6 * 7));', compile_source("print 6 * 7;", "cplus"))
    def test_csharp2(self):
        self.assertEqual(compile_source("say 6 * 7;", "csharp2"), "System.Console.WriteLine((6 * 7));\n")
    def test_bad_programs(self):
        for source in ["print __import__('os');", "print 1 / 2;", "print True;", "print 2147483647 + 1;", "print 1", ""]:
            with self.subTest(source=source), self.assertRaises(ValueError):
                compile_source(source, "cplus")
    def test_unknown_dialect(self):
        with self.assertRaises(ValueError):
            compile_source("print 1;", "unknown")
    def test_limits(self):
        with self.assertRaises(ValueError):
            compile_source("print " + "1+"*100 + "1;", "cplus")
        with self.assertRaises(ValueError):
            compile_source(" " * 4097, "cplus")

if __name__ == "__main__":
    unittest.main()

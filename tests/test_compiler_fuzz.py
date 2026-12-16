"""Deterministic bounded grammar generation; not a coverage-guided fuzzer."""
import random
import unittest
from experimental.compiler import parse_source

class CompilerGeneratedTests(unittest.TestCase):
    def test_generated_expressions(self):
        rng = random.Random(4203)
        for _ in range(250):
            a, b, c = [rng.randint(-100, 100) for _ in range(3)]
            expr = f"({a} + {b}) * ({c} - 1)"
            expected = (a + b) * (c - 1)
            for dialect, cmd in (("cplus", "print"), ("csharp2", "say")):
                with self.subTest(dialect=dialect, expr=expr):
                    self.assertEqual(parse_source(f"{cmd} {expr};", dialect)[0]["value"], expected)

    def test_generated_overflows(self):
        rng = random.Random(77)
        for _ in range(100):
            n = rng.randint(1, 100000)
            with self.assertRaises(ValueError):
                parse_source(f"print 2147483647 + {n};", "cplus")

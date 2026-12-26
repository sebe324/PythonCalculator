import unittest

import MyMathLibrary as mml


class IncompleteInputTests(unittest.TestCase):
    def test_live_preview(self):
        for expression in ("(((9+2)-", "1+2)", "(1+2", "sin(", "abs()", "5+",
                           ".", "1.2.3", "9" * 400, "2+3/0", "1(2)"):
            with self.subTest(expression=expression):
                self.assertEqual(mml.calculateRPN(mml.convertToRPN(expression)), 0)

    def test_invalid_postfix(self):
        for tokens in (" ", "sin", "1 +", "1 2", ". 1 +"):
            with self.subTest(tokens=tokens):
                self.assertEqual(mml.calculateRPN(tokens), 0)

    def test_edit_then_finish(self):
        expression = "(((9+2)-3)*.5)"
        for end in range(len(expression)):
            mml.calculateRPN(mml.convertToRPN(expression[:end]))
        self.assertEqual(mml.calculateRPN(mml.convertToRPN(expression)), 4)
        self.assertEqual(mml.calculateRPN(mml.convertToRPN("1+0/2")), 1)


if __name__ == "__main__":
    unittest.main()

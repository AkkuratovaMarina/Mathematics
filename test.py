import subprocess
import sys

class TestRunner:
    def __init__(self):
        self.passed = 0
        self.failed = 0
        self.total = 0
    
    def run_test(self, name, expected, input_data):
        self.total += 1
        try:
            result = subprocess.run(
                ['./lab3'],
                input=input_data,
                capture_output=True,
                text=True,
                timeout=2
            )
            actual = result.stdout.strip()
            
            if actual == expected:
                print(f"✓ PASS: {name}")
                self.passed += 1
                return True
            else:
                print(f"✗ FAIL: {name}")
                print(f"  Expected: {expected}")
                print(f"  Actual:   {actual}")
                if result.stderr:
                    print(f"  Stderr:   {result.stderr.strip()}")
                self.failed += 1
                return False
        except subprocess.TimeoutExpired:
            print(f"✗ TIMEOUT: {name}")
            self.failed += 1
            return False
        except Exception as e:
            print(f"✗ ERROR: {name} - {e}")
            self.failed += 1
            return False
    
    def print_summary(self):
        print("\n" + "="*50)
        print(f"Results: {self.passed} passed, {self.failed} failed out of {self.total}")
        print("="*50)
        return self.failed == 0

def main():
    runner = TestRunner()
    
    print("="*50)
    print("Running tests for lab3")
    print("="*50 + "\n")
    
    # ========== EVALUATE TESTS ==========
    print("--- Tests: evaluate ---")
    
    runner.run_test("evaluate: 2+2", "4", 
        "evaluate\n0\n2+2\n")

    runner.run_test("evaluate: 2+2*3", "8",
        "evaluate\n0\n2+2*3\n")

    runner.run_test("evaluate: x*x+y*2", "17",
        "evaluate\n2\nx y\n3 4\nx*x+y*2\n")

    runner.run_test("evaluate: 2^3", "8",
        "evaluate\n0\n2^3\n")

    runner.run_test("evaluate: 10/2", "5",
        "evaluate\n0\n10/2\n")

    runner.run_test("evaluate: -5+3", "-2",
        "evaluate\n0\n-5+3\n")

    runner.run_test("evaluate: (2+3)*4", "20",
        "evaluate\n0\n(2+3)*4\n")

    runner.run_test("evaluate: sin(0)", "0",
        "evaluate\n0\nsin(0)\n")

    runner.run_test("evaluate: cos(0)", "1",
        "evaluate\n0\ncos(0)\n")

    runner.run_test("evaluate: sqrt(16)", "4",
        "evaluate\n0\nsqrt(16)\n")

    runner.run_test("evaluate: log(2.718282)", "1",
        "evaluate\n0\nlog(2.718282)\n")

    runner.run_test("evaluate: exp(0)", "1",
        "evaluate\n0\nexp(0)\n")
    
    print()
    
    # ========== DERIVATIVE TESTS ==========
    print("--- Tests: derivative ---")
    
    runner.run_test("derivative: x^2", "2 x",
        "derivative\n1\nx\nx^2\n")
    
    runner.run_test("derivative: x^2+2*x+1", "2 x + 2",
        "derivative\n1\nx\nx^2+2*x+1\n")
    
    runner.run_test("derivative: x^3", "3 x^2",
        "derivative\n1\nx\nx^3\n")
    
    runner.run_test("derivative: sin(x)", "cos(x) * 1",
        "derivative\n1\nx\nsin(x)\n")
    
    runner.run_test("derivative: cos(x)", "-sin(x) * 1",
        "derivative\n1\nx\ncos(x)\n")
    
    print()
    
    # ========== EVALUATE_DERIVATIVE TESTS ==========
    print("--- Tests: evaluate_derivative ---")
    
    runner.run_test("evaluate_derivative: x^2 at x=3", "6",
        "evaluate_derivative\n1\nx\n3\nx^2\n")
    
    runner.run_test("evaluate_derivative: x^2+2*x at x=1", "4",
        "evaluate_derivative\n1\nx\n1\nx^2+2*x\n")
    
    runner.run_test("evaluate_derivative: sin(x) at x=0", "1",
        "evaluate_derivative\n1\nx\n0\nsin(x)\n")
    
    runner.run_test("evaluate_derivative: cos(x) at x=0", "0",
        "evaluate_derivative\n1\nx\n0\ncos(x)\n")
    
    runner.run_test("evaluate_derivative: exp(x) at x=0", "1",
        "evaluate_derivative\n1\nx\n0\nexp(x)\n")
    
    print()
    
    # ========== ERROR TESTS ==========
    print("--- Tests: error handling ---")
    
    runner.run_test("ERROR: unknown variable", "ERROR Unknown variable: z",
        "evaluate\n1\nx\n5\nx+z\n")
    
    runner.run_test("ERROR: division by zero", "ERROR Division by zero",
        "evaluate\n0\n10/0\n")
    
    runner.run_test("ERROR: sqrt(-1)", "ERROR Domain error",
        "evaluate\n0\nsqrt(-1)\n")
    
    runner.run_test("ERROR: log(-1)", "ERROR Domain error",
        "evaluate\n0\nlog(-1)\n")
    
    runner.run_test("ERROR: 0002", "ERROR ....",
        "evaluate\n0\n0002\n")
    
    runner.run_test("ERROR: sin + cos", "ERROR ....",
        "evaluate\n2\nsin cos\n1 2\nsin + cos\n")
    
    print()
    
    # ========== DEFAULT TESTS 1 ==========
    print("--- Tests: Simple Evaluation ---")
    
    runner.run_test("evaluate: 1 + 1", "2",
        "evaluate\n1\nx\n0\n1 + 1\n")
    
    runner.run_test("evaluate: 1 + 1", "2",
        "evaluate\n1\nx\n0\n1+1\n")
    
    runner.run_test("evaluate: 1 + 1", "2",
        "evaluate\n1\nx\n0\n1 +1\n")
    
    runner.run_test("evaluate: 1 + 1", "2",
        "evaluate\n1\nx\n0\n1+ 1\n")
    
    runner.run_test("evaluate: 1 + 1", "2",
        "evaluate\n1\nx\n0\n1      +      1\n")
    
    runner.run_test("evaluate: 0", "0",
        "evaluate\n1\nx\n0\n0\n")
    
    runner.run_test("evaluate: 0+0", "0",
        "evaluate\n1\nx\n0\n0+0\n")
    
    runner.run_test("evaluate: 0/1", "0",
        "evaluate\n1\nx\n0\n0/1\n")
    
    runner.run_test("evaluate: 5/0", "inf",
        "evaluate\n1\nx\n0\n0/5/0")
    
    runner.run_test("evaluate: 2 + 4 * 5", "22",
        "evaluate\n1\nx\n0\n2 + 4 * 5\n")
    
    runner.run_test("evaluate: 2+ 4 * 5", "22",
        "evaluate\n1\nx\n0\n2+ 4 * 5\n")
    
    runner.run_test("evaluate: 2 + 4 * 5", "22",
        "evaluate\n1\nx\n0\n2 + 4* 5\n")
    
    runner.run_test("evaluate: 2 + 4 * 5", "22",
        "evaluate\n1\nx\n0\n2 +4* 5\n")
    
    runner.run_test("evaluate: 6/3", "2",
        "evaluate\n1\nx\n0\n6/3\n")
    
    runner.run_test("evaluate: 5/2", "2.5",
        "evaluate\n1\nx\n0\n5/2\n")
    
    runner.run_test("evaluate: 2/5", "0.4",
        "evaluate\n1\nx\n0\n2/5\n")
    
    runner.run_test("evaluate: 2 * 2 + 5", "9",
        "evaluate\n1\nx\n0\n2 * 2 + 5\n")
    
    runner.run_test("evaluate: 2^2 + 5", "9",
        "evaluate\n1\nx\n0\n2^2 + 5\n")
    
    runner.run_test("evaluate: 2^2*5", "20",
        "evaluate\n1\nx\n0\n2^2*5\n")
    
    runner.run_test("evaluate: 2 + 5*2^4", "82",
        "evaluate\n1\nx\n0\n2 + 5*2^4\n")
    
    runner.run_test("evaluate: (2 + 5)*2^4", "112",
        "evaluate\n1\nx\n0\n(2 + 5)*2^4\n")
    
    runner.run_test("evaluate: 2 + (5 * 2) ^ 4", "10002",
        "evaluate\n1\nx\n0\n2 + (5 * 2) ^ 4\n")
    
    runner.run_test("evaluate: 2 + 5 * (2 ^ 4)", "82",
        "evaluate\n1\nx\n0\n2 + 5 * (2 ^ 4)\n")
    
    runner.run_test("evaluate: (2 + 5 * 2) ^ 4", "20736",
        "evaluate\n1\nx\n0\n(2 + 5 * 2) ^ 4\n")
    
    runner.run_test("evaluate: ((2 + 5) * 2) ^ 4", "38416",
        "evaluate\n1\nx\n0\n((2 + 5) * 2) ^ 4\n")
    
    runner.run_test("evaluate: 6/(3)", "2",
        "evaluate\n1\nx\n0\n6/(3)\n")
    
    runner.run_test("evaluate: (6/3)", "2",
        "evaluate\n1\nx\n0\n(6/3)\n")
    
    runner.run_test("evaluate: -3 + 3", "0",
        "evaluate\n1\nx\n0\n-3 + 3\n")
    
    runner.run_test("evaluate: -2 + 5", "3",
        "evaluate\n1\nx\n0\n-2 + 5\n")
    
    runner.run_test("evaluate: -2 * 4", "-8",
        "evaluate\n1\nx\n0\n-2 * 4\n")
    
    runner.run_test("evaluate: -2^2", "-4",
        "evaluate\n1\nx\n0\n-2^2\n")
    
    runner.run_test("evaluate: 2 + -2^2", "-2",
        "evaluate\n1\nx\n0\n2 + -2^2\n")
    
    runner.run_test("evaluate: 2 * -2^2", "-8",
        "evaluate\n1\nx\n0\n2 * -2^2\n")
    
    runner.run_test("evaluate: 2^-2", "0.25",
        "evaluate\n1\nx\n0\n2^-2\n")
    
    runner.run_test("evaluate: (-2)^2", "4",
        "evaluate\n1\nx\n0\n(-2)^2\n")
    
    runner.run_test("evaluate: -2^2", "-4",
        "evaluate\n1\nx\n0\n-2^2\n")
    
    runner.run_test("evaluate: -2^4", "-16",
        "evaluate\n1\nx\n0\n-2^4\n")
    
    runner.run_test("evaluate: (-2)^4", "16",
        "evaluate\n1\nx\n0\n(-2)^4\n")
    
    runner.run_test("evaluate: 2^-1", "0.5",
        "evaluate\n1\nx\n0\n2^-1\n")
    
    runner.run_test("evaluate: 2^-2", "0.25",
        "evaluate\n1\nx\n0\n2^-2\n")
    
    runner.run_test("evaluate: 4^-2", "0.0625",
        "evaluate\n1\nx\n0\n4^-2\n")
    
    runner.run_test("evaluate: (-2)^3", "-8",
        "evaluate\n1\nx\n0\n(-2)^3\n")
    
    runner.run_test("evaluate: (-2)^5", "-32",
        "evaluate\n1\nx\n0\n(-2)^5\n")
    
    runner.run_test("evaluate: 2^3/2", "4",
        "evaluate\n1\nx\n0\n2^3/2\n")
    
    runner.run_test("evaluate: 2^2^2^2^2", "inf",
        "evaluate\n1\nx\n0\n2^2^2^2^2\n")
    
    runner.run_test("evaluate: 1+1+1+1+1+1+1+1+1+1", "10",
        "evaluate\n1\nx\n0\n1+1+1+1+1+1+1+1+1+1\n")
    
    runner.run_test("evaluate: 1-2+3-4+5-6+7-8+9", "5",
        "evaluate\n1\nx\n0\n1-2+3-4+5-6+7-8+9\n")
    
    runner.run_test("evaluate: 2^3^2", "512",
        "evaluate\n1\nx\n0\n2^3^2\n")
    
    runner.run_test("evaluate: 3^2^2", "81",
        "evaluate\n1\nx\n0\n3^2^2\n")
    
    runner.run_test("evaluate: 2^2^2^2", "65536",
        "evaluate\n1\nx\n0\n2^2^2^2\n")
    
    runner.run_test("evaluate: +2", "2",
        "evaluate\n1\nx\n0\n+2\n")
    
    runner.run_test("evaluate: ++2", "2",
        "evaluate\n1\nx\n0\n++2\n")
    
    runner.run_test("evaluate: +-2", "-2",
        "evaluate\n1\nx\n0\n+-2\n")
    
    runner.run_test("evaluate: -+2", "-2",
        "evaluate\n1\nx\n0\n-+2\n")
    
    runner.run_test("evaluate: --2", "2",
        "evaluate\n1\nx\n0\n--2\n")
    
    runner.run_test("evaluate: ---2", "-2",
        "evaluate\n1\nx\n0\n---2\n")
    
    runner.run_test("evaluate: ----2", "2",
        "evaluate\n1\nx\n0\n----2\n")
    
    runner.run_test("evaluate: 2 + --2", "4",
        "evaluate\n1\nx\n0\n2 + --2\n")
    
    runner.run_test("evaluate: 2 + ---2", "0",
        "evaluate\n1\nx\n0\n2 + ---2\n")
    
    runner.run_test("evaluate: (-3)", "-3",
        "evaluate\n1\nx\n0\n(-3)\n")
    
    runner.run_test("evaluate: (+3)", "3",
        "evaluate\n1\nx\n0\n(+3)\n")
    
    runner.run_test("evaluate: -(3)", "-3",
        "evaluate\n1\nx\n0\n-(3)\n")
    
    runner.run_test("evaluate: +(3)", "3",
        "evaluate\n1\nx\n0\n+(3)\n")
    
    runner.run_test("evaluate: 2*-3", "-6",
        "evaluate\n1\nx\n0\n2*-3\n")
    
    runner.run_test("evaluate: 2*+3", "6",
        "evaluate\n1\nx\n0\n2*+3\n")
    
    runner.run_test("evaluate: 2--3", "5",
        "evaluate\n1\nx\n0\n2--3\n")
    
    runner.run_test("evaluate: 2+-3", "-1",
        "evaluate\n1\nx\n0\n2+-3\n")
    
    runner.run_test("evaluate: ((((2))))", "2",
        "evaluate\n1\nx\n0\n((((2))))\n")
    
    runner.run_test("evaluate: ((((((3+4))))))", "7",
        "evaluate\n1\nx\n0\n((((((3+4))))))\n")
    
    runner.run_test("evaluate: 2 + 3 * 4 + 5 * 6 + 7 * 8", "100",
        "evaluate\n1\nx\n0\n2 + 3 * 4 + 5 * 6 + 7 * 8\n")
    
    runner.run_test("evaluate: (2 + 3) * (4 + 5) * (6 + 7)", "585",
        "evaluate\n1\nx\n0\n(2 + 3) * (4 + 5) * (6 + 7)\n")
    
    runner.run_test("evaluate: 2 + 3 * 4 ^ 2 / 5 - 6", "5.6",
        "evaluate\n1\nx\n0\n2 + 3 * 4 ^ 2 / 5 - 6\n")
    
    runner.run_test("evaluate: 0.5 + 0.25", "0.75",
        "evaluate\n1\nx\n0\n0.5 + 0.25\n")
    
    runner.run_test("evaluate: 2.5 * 4", "10",
        "evaluate\n1\nx\n0\n2.5 * 4\n")
    
    runner.run_test("evaluate: 1.2^2", "1.44",
        "evaluate\n1\nx\n0\n1.2^2\n")
    
    runner.run_test("evaluate: 0", "0",
        "evaluate\n1\nx\n0\n0\n")
    
    runner.run_test("evaluate: 0+0", "0",
        "evaluate\n1\nx\n0\n0+0\n")
    
    runner.run_test("evaluate: 0*5", "0",
        "evaluate\n1\nx\n0\n0*5\n")
    
    runner.run_test("evaluate: 5*0", "0",
        "evaluate\n1\nx\n0\n5*0\n")
    
    runner.run_test("evaluate: 0^2", "0",
        "evaluate\n1\nx\n0\n0^2\n")
    
    runner.run_test("evaluate: 2^0", "1",
        "evaluate\n1\nx\n0\n2^0\n")
    
    runner.run_test("evaluate: 5^1", "5",
        "evaluate\n1\nx\n0\n5^1\n")
    
    runner.run_test("evaluate: 5*1", "5",
        "evaluate\n1\nx\n0\n5*1\n")
    
    runner.run_test("evaluate: 5+0", "5",
        "evaluate\n1\nx\n0\n5+0\n")
    
    runner.run_test("evaluate: 5-0", "5",
        "evaluate\n1\nx\n0\n5-0\n")
    
    runner.run_test("evaluate: -0.5", "-0.5",
        "evaluate\n1\nx\n0\n-0.5\n")
    
    runner.run_test("evaluate: (-0.5)", "-0.5",
        "evaluate\n1\nx\n0\n(-0.5)\n")
    
    runner.run_test("evaluate: 2*-0.5", "-1",
        "evaluate\n1\nx\n0\n2*-0.5\n")
    
    runner.run_test("evaluate: 0.5^2", "0.25",
        "evaluate\n1\nx\n0\n0.5^2\n")
    
    runner.run_test("evaluate: 2^0.5", "1.41421",
        "evaluate\n1\nx\n0\n2^0.5\n")
    
    print()
    
    # ========== DEFAULT TESTS 2 ==========
    print("--- Tests: Variable Evaluation ---")
    
    runner.run_test("evaluate: x + y + z", "6",
        "evaluate\n3\nz x y\n3 1 2\nx + y + z\n")
    
    runner.run_test("evaluate: x^y + y^x", "17",
        "evaluate\n2\nx y\n2 3\nx^y + y^x\n")
    
    runner.run_test("evaluate: x^2 + x", "2",
        "evaluate\n1\nx\n-2\nx^2 + x\n")
    
    runner.run_test("evaluate: x + y*z + x^y + z^x", "38",
        "evaluate\n3\nx y z\n2 3 4\nx + y*z + x^y + z^x\n")
    
    runner.run_test("evaluate: x + y*z + x^y + z^x", "5.30882",
        "evaluate\n3\nx y z\n2 -3.2 4\nx + y*z + x^y + z^x\n")
    
    runner.run_test("evaluate: x + y*z + x^y + z^x", "1571.76",
        "evaluate\n3\nx y z\n0.1 -3.2 4.5 \nx + y*z + x^y + z^x\n")
    
    runner.run_test("evaluate: sin(x)", "0",
        "evaluate\n1\nx\n0\nsin(x)\n")
    
    runner.run_test("evaluate: sin(cos(x))", "0.514395",
        "evaluate\n1\nx\n1\nsin(cos(x))\n")
    
    runner.run_test("evaluate: sin(x) + y^2", "4.84147",
        "evaluate\n2\nx y\n1 2\nsin(x) + y^2\n")
    
    runner.run_test("evaluate: sin(x)^2", "0.826822",
        "evaluate\n1\nx\n2\nsin(x)^2\n")
    
    runner.run_test("evaluate: sin(x^2)", "-0.756802",
        "evaluate\n1\nx\n2\nsin(x^2)\n")
    
    runner.run_test("evaluate: sqrt(z) + log(y) + cos(x)", "3.23345",
        "evaluate\n3\nx y z\n1 2 4\nsqrt(z) + log(y) + cos(x)\n")
    
    runner.run_test("evaluate: SiN(x)", "0.841471",
        "evaluate\n1\nx\n1\nSiN(x)\n")
    
    runner.run_test("evaluate: sQrT(x^2)", "1",
        "evaluate\n1\nx\n1\nsQrT(x^2)\n")
    
    runner.run_test("evaluate: log(x)", "-inf",
        "evaluate\n1\nx\n0\nlog(x)\n")
    
    runner.run_test("evaluate: sin(x) + cos(y^2) * sqrt(z + x^y)", "-0.465816",
        "evaluate\n3\nx y z\n1 2 3\nsin(x) + cos(y^2) * sqrt(z + x^y)\n")
    
    print()
    
    # ========== DEFAULT TESTS 3 ==========
    print("--- Tests: Derivative Evaluation ---")
    
    runner.run_test("evaluate_derivative: 5 at x=10", "0",
        "evaluate_derivative\n1\nx\n10\n5\n")
    
    runner.run_test("evaluate_derivative: x^2 at x=2", "4",
        "evaluate_derivative\n1\nx\n2\nx^2\n")
    
    runner.run_test("evaluate_derivative: x^3 at x=3", "27",
        "evaluate_derivative\n1\nx\n3\nx^3\n")
    
    runner.run_test("evaluate_derivative: x*x at x=2", "4",
        "evaluate_derivative\n1\nx\n2\nx*x\n")
    
    runner.run_test("evaluate_derivative: x*(x+1) at x=3", "7",
        "evaluate_derivative\n1\nx\n3\nx*(x+1)\n")
    
    runner.run_test("evaluate_derivative: 1/x at x=2", "-0.25",
        "evaluate_derivative\n1\nx\n2\n1/x\n")
    
    runner.run_test("evaluate_derivative: sin(x) at x=0", "1",
        "evaluate_derivative\n1\nx\n0\nsin(x)\n")
    
    runner.run_test("evaluate_derivative: cos(x) at x=0", "-0",
        "evaluate_derivative\n1\nx\n0\ncos(x)\n")
    
    runner.run_test("evaluate_derivative: log(x) at x=1", "1",
        "evaluate_derivative\n1\nx\n1\nlog(x)\n")
    
    runner.run_test("evaluate_derivative: sqrt(x) at x=4", "0.25",
        "evaluate_derivative\n1\nx\n4\nsqrt(x)\n")
    
    runner.run_test("evaluate_derivative: sin(x^2) at x=2", "-2.61457",
        "evaluate_derivative\n1\nx\n2\nsin(x^2)\n")
    
    runner.run_test("evaluate_derivative: sin(2*x) at x=1", "-0.832294",
        "evaluate_derivative\n1\nx\n1\nsin(2*x)\n")
    
    runner.run_test("evaluate_derivative: x*y at x=2 y=3", "3",
        "evaluate_derivative\n2\nx y\n2 3\nx*y\n")
    
    runner.run_test("evaluate_derivative: sin(x*y) at x=1 y=2", "-0.832294",
        "evaluate_derivative\n2\nx y\n1 2\nsin(x*y)\n")
    
    runner.run_test("evaluate_derivative: y^2 at x=5 y=7", "0",
        "evaluate_derivative\n2\nx y\n5 7\ny^2\n")
    
    runner.run_test("evaluate_derivative: x^3 at x=-2", "12",
        "evaluate_derivative\n1\nx\n-2\nx^3\n")
    
    runner.run_test("evaluate_derivative: x^2 at x=0.5", "1",
        "evaluate_derivative\n1\nx\n0.5\nx^2\n")
    
    runner.run_test("evaluate_derivative: x^2 + sin(x*y) + sqrt(z + x^y) at x=1 y=2 z=3", "1.66771",
        "evaluate_derivative\n3\nx y z\n1 2 3\nx^2 + sin(x*y) + sqrt(z + x^y)\n")
    
    print()
    
    # ========== DEFAULT TESTS 4 ==========
    print("--- Tests: Symbolic Derivative ---")
    
    runner.run_test("derivative: 5", "0",
        "derivative\n1\nx\n5\n")
    
    runner.run_test("derivative: x", "1",
        "derivative\n1\nx\nx\n")
    
    runner.run_test("derivative: y", "0",
        "derivative\n2\nx y\ny\n")
    
    runner.run_test("derivative: x + x", "2",
        "derivative\n1\nx\nx + x\n")
    
    runner.run_test("derivative: x^2", "2*x",
        "derivative\n1\nx\nx^2\n")
    
    runner.run_test("derivative: x^3", "3*x^2",
        "derivative\n1\nx\nx^3\n")
    
    runner.run_test("derivative: 3*x^2", "3*2*x",
        "derivative\n1\nx\n3*x^2\n")
    
    runner.run_test("derivative: x*x", "x+x",
        "derivative\n1\nx\nx*x\n")
    
    runner.run_test("derivative: x*(x+1)", "x+1+x",
        "derivative\n1\nx\nx*(x+1)\n")
    
    runner.run_test("derivative: 1/x", "-1/x^2",
        "derivative\n1\nx\n1/x\n")
    
    runner.run_test("derivative: x/(x+1)", "((x+1)-x)/((x+1)^2)",
        "derivative\n1\nx\nx/(x+1)\n")
    
    runner.run_test("derivative: sin(x)", "cos(x)",
        "derivative\n1\nx\nsin(x)\n")
    
    runner.run_test("derivative: cos(x)", "-sin(x)",
        "derivative\n1\nx\ncos(x)\n")
    
    runner.run_test("derivative: log(x)", "1/x",
        "derivative\n1\nx\nlog(x)\n")
    
    runner.run_test("derivative: sqrt(x)", "1/2*sqrt(x)",
        "derivative\n1\nx\nsqrt(x)\n")
    
    runner.run_test("derivative: sin(2*x)", "2*cos(2*x)",
        "derivative\n1\nx\nsin(2*x)\n")
    
    runner.run_test("derivative: sin(x^2)", "(cos(x^2))*(2*x)",
        "derivative\n1\nx\nsin(x^2)\n")
    
    runner.run_test("derivative: log(x^2)", "(2*x)/(x^2)",
        "derivative\n1\nx\nlog(x^2)\n")
    
    runner.run_test("derivative: x^2 + sin(x*y) + y^2", "2*x+(cos(x*y))*y",
        "derivative\n2\nx y\nx^2 + sin(x*y) + y^2\n")
    
    runner.run_test("derivative: ((((x^2))))", "2*x",
        "derivative\n1\nx\n((((x^2))))\n")
    
    runner.run_test("derivative: sin(x*x)", "(2*x)*(cos(x*x))",
        "derivative\n1\nx\nsin(x*x)\n")
    
    runner.run_test("derivative: sin(x*x)*cos(x*x)", "(cos(x*x))*(2*x)*cos(x*x)+(-sin(x*x))*(2*x)*sin(x*x)",
        "derivative\n1\nx\nsin(x*x)*cos(x*x)\n")
    
    runner.run_test("derivative: sin(cos(log(x*x)))", "(cos(cos(log(x*x))))*(-sin(log(x*x)))*((2*x)/(x*x))",
        "derivative\n1\nx\nsin(cos(log(x*x)))\n")
     
    runner.run_test("derivative: sqrt(sqrt(x))", "(1/(2*sqrt(x)))/(2*sqrt(sqrt(x)))",
        "derivative\n1\nx\nsqrt(sqrt(x))\n")
     
    runner.run_test("derivative: sqrt(x^2)", "(2*x)/(2*sqrt(x^2))",
        "derivative\n1\nx\nsqrt(x^2)\n")
     
    runner.run_test("derivative: sqrt(sin(x))", "(cos(x))/(2*sqrt(sin(x)))",
        "derivative\n1\nx\nsqrt(sin(x))\n")
     
    runner.run_test("derivative: sqrt(2*x)", "2/(2*sqrt(2*x))",
        "derivative\n1\nx\nsqrt(2*x)\n")

    # ========== SUMMARY ==========
    success = runner.print_summary()
    sys.exit(0 if success else 1)

if __name__ == "__main__":
    main()
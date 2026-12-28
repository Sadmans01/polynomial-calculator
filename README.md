# Polynomial Calculator

A C++ program that represents polynomials as linked lists and performs
addition, subtraction, multiplication, and simplification.

Built for CS381 in 2023.

## How it works

Each linked-list node stores a coefficient and an exponent. The program parses
two polynomial strings, combines their terms for each operation, and produces
a canonical form by ordering powers and combining like terms.

## Build and run

Requires a C++17 compiler and Make. Run from the project root:

```sh
make
./build/polynomial-calculator
```

Or compile directly:

```sh
g++ -std=c++17 src/polynomial.cpp -o polynomial-calculator
./polynomial-calculator
```

The program reads two lines from `input.txt` and writes results to `output.txt`.
Use `x` as the variable, integer coefficients, single-digit nonnegative input
exponents, and no spaces between terms.

## Example

Input:

```text
3x^2+2x+1
x+1
```

Results:

```text
Canonical form: 3x^2+2x+1
Sum:            3x^2+3x+2
Difference:     3x^2+x
Product:        3x^3+5x^2+3x+1
```

This version focuses on linked-list operations and the input format above.
Constant-only expressions, malformed input, and complete memory cleanup need
further work.

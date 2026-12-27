# Definite Integral Calculator

A Windows console application in C++ that computes definite integrals numerically. Enter a function by hand or load several from a file, then choose an integration method.

First-year coursework for Programming and Algorithmic Languages, Igor Sikorsky Kyiv Polytechnic Institute, spring 2025. Grade: 97/100.

## Features

- Three methods: left rectangle, trapezoidal and Simpson's rule
- Accuracy control: doubles the number of subintervals until two successive results differ by no more than the chosen precision
- Reads several integrals from one text file
- Appends results to a file, so methods can be compared on the same integral

## Design

`IntegrationMethod` is an abstract class, and each method implements its `integrate()` function. The method is chosen at run time, so a new one can be added without changing the existing ones. `UserFunction` parses the typed expression with ExprTk.

## Build

Requires Windows and a C++17 compiler.

1. Download [ExprTk](https://www.partow.net/programming/exprtk/) and put `exprtk.hpp` next to `Integral_Calculator.cpp`.
2. Compile:

```
g++ -std=c++17 -O2 Integral_Calculator.cpp -o Integral_Calculator
```

In Visual Studio, add the `/bigobj` compiler option if you get a "too many sections" error.

## Input file format

One integral per line: `function; lower_bound upper_bound precision`

```
sin(x); 0 3.141593 0.0001
```

See `examples.txt` for more.

## Limitations

- Runs only on Windows, because the menu uses `windows.h` and `conio.h`
- For typed functions, undefined values are checked at about 11 points, so some can be missed. File input skips this check.
- Bounds and precision must be numbers, and precision must be positive

## Credits

Expression parsing by [ExprTk](https://www.partow.net/programming/exprtk/) (Arash Partow, MIT License).

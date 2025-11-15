# CLICalc

[![C++](https://img.shields.io/badge/C%2B%2B-17-brightgreen.svg)](https://isocpp.org/)  
A small command-line calculator written in C++ that evaluates arithmetic expressions using a Reverse Polish Notation (RPN) pipeline and supports several math functions and unit conversions.

> [!note]
> `clicalc` is designed to be lightweight and portable. It uses a simple RPN-based evaluation engine and a small CLI layer for parsing expressions.

## Features

- Standard arithmetic: +, -, *, x (alternate multiplication), / and parentheses
- Trigonometric and math functions: sin, cos, tan, asin, acos, atan, sinh, cosh, tanh, log, log10, exp, sqrt
- Unit conversion mode for simple multiplicative conversions (e.g. `KiB -> Byte`)
- Pretty-printed intermediate steps (when verbose mode enabled)

## Quick glance

- Project root: `CMakeLists.txt`
- Main entry point: `src/main.cc`
- Expression parsing and evaluation pipeline:
  - `src/rpn.cc` — Turn infix expression into RPN
  - `src/calNode.cc` — Tokenize RPN into nodes
  - `src/cal.hpp` & `src/proc.hpp` — Evaluate RPN nodes
  - `src/uconv.hpp` — Unit conversion map and helpers
  - CLI: `src/cliopt.hpp` (uses `cxxopts`)

## Install and build

> [!tip]
> These instructions assume a Unix-like system (macOS, Linux). On macOS you can use Homebrew; on Linux use your package manager for dependencies.

1. Make a build directory and configure:

```bash
cmake -S . -B build
```

1. Build with CMake:

```bash
mkdir -p build/bin
cd build
cmake ..
make -j8
cd ..
```

1. The executable will be in `build/bin/clicalc`.

### Dependencies

- C++17 (compiler with support for -std=c++17)
- CMake 3.10+
- cxxopts — CLI options parser (header-only). If missing:
  - Install with vcpkg: `vcpkg install cxxopts`
  - Or drop `cxxopts.hpp` into your include path

## Usage

Basic syntax uses `-i` or positional argument for the expression:

```bash
# Evaluate an expression (the trailing '=' is optional, the program appends it)
./build/bin/clicalc -i "2+3*4"
# or as positional
./build/bin/clicalc "2+3*4"

# Verbose mode prints details
./build/bin/clicalc -v "(1+2)*3"
```

If you enter functions, enclose their arguments in parentheses. Examples:

```bash
./build/bin/clicalc "sin(0)"
./build/bin/clicalc "log10(1000)"
./build/bin/clicalc "sqrt(2)"
```

### Unit conversion mode

Use `-c` or `--unit_convert`, and set `--unit_from` (`-u1`) and `--unit_to` (`-u2`). Only multiplicative conversions are supported (as defined in `src/uconv.hpp`).

```bash
./build/bin/clicalc -c -i "1" -u1 KiB -u2 Byte
# expected: "1 KiB = 1024 Byte"
```

Allowed units include (case-sensitive): `Byte`, `KiB`, `MiB`, `GiB`, `TiB`, `KB`, `MB`, `GB`, `TB`, `B`, `M`, `K`.

> [!warning]
> Unit conversions are multiplicative only and use a small, pre-defined map — edge cases like non-numeric units will throw exceptions.

## Examples

- Quick arithmetic: `./build/bin/clicalc "12/3+5="`
- Using math functions: `./build/bin/clicalc "sqrt(2)+cos(0)="`
- Verbose step tracing: `./build/bin/clicalc -v "2*(3+4)="`

## How it works (short)

1. The CLI layer accepts an expression and flags.
2. `convertMathExp2Digits()` turns function calls like `sin(...)` into numbers (it recursively evaluates inner expressions), then the expression is converted into RPN by `rPN()`.
3. RPN tokens are tokenized into `calNode` objects and evaluated using `omni_cal()`.

## Developer notes

- The project is intentionally small: no heavy dependencies beyond `cxxopts`.
- `CMakeLists.txt` constructs the executable and exports compile commands for tooling.
- To run quickly during development:

```bash
cmake -S . -B build && cmake --build build --target clicalc
./build/bin/clicalc -i "2+3*4"
```

## Contributing

Contributions and bug reports are welcome. Please open issues and PRs with tests or usage examples.

---

If you want, I can add a test harness or simple unit tests and a CI config next — tell me how you'd like to test evaluation results (e.g., map of inputs to expected outputs).

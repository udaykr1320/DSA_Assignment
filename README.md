# StackCalc

StackCalc is a small expression calculator for demonstrating how stacks are used in a third-semester Data Structures and Algorithms project. The browser sends an infix expression to an Express server, which starts a C program. The C program converts the expression to postfix notation and evaluates it using manually implemented array-based stacks.

## Problem statement

Build a calculator that can process arithmetic expressions with operator precedence and parentheses, while making the stack operations visible to the user.

## Objectives

- Implement stack operations using arrays in C.
- Convert infix expressions into postfix notation.
- Evaluate postfix expressions using a second stack.
- Show the postfix conversion result, answer, and evaluation stack trace in a simple web page.

## Features

- Supports `+`, `-`, `*`, `/`, `%`, `^`, parentheses, multi-digit values, decimals, and unary `+`/`-`.
- Respects operator precedence; exponentiation is right-associative.
- Reports invalid expressions, invalid characters, unbalanced parentheses, division/modulo by zero, and numeric overflow.
- Displays the original infix expression, converted postfix expression, result, and each postfix evaluation stack state.
- Responsive dark interface with a keypad and keyboard input.
- JavaScript does not evaluate the arithmetic expression; all conversion and calculation happens in C.

## Technology stack

- C11 and GCC — stack implementation, conversion, evaluation, and trace generation.
- Node.js and Express — small HTTP server and safe C-program process launch.
- HTML, CSS, and JavaScript — calculator interface.

## Why use a stack?

An operator stack holds operators and parentheses while converting infix notation to postfix notation. The operator precedence rules determine when an operator is popped into the postfix output. A second stack evaluates the postfix expression: numbers are pushed, then operators pop their operands and push the computed value. This avoids evaluating expressions in JavaScript and makes the data structure visible in the program.

## Algorithm

1. Scan the input from left to right, ignoring whitespace.
2. Add numbers to the postfix sequence. Push opening parentheses and unary signs onto the operator stack.
3. For each binary operator, pop operators with higher precedence (or equal precedence for left-associative operators) until the new operator can be pushed. `^` is right-associative.
4. On a closing parenthesis, pop operators through the matching opening parenthesis. Reject unbalanced parentheses or missing operands.
5. Evaluate postfix tokens with a numeric stack. Push each number; for an operator, pop its operand(s), calculate, and push the result.
6. Capture the numeric stack after each postfix token and return those steps to the browser.

## Sample expressions

| Infix expression | Postfix expression | Result |
| --- | --- | ---: |
| `10 + 20` | `10 20 +` | 30 |
| `10 + 5 * 2` | `10 5 2 * +` | 20 |
| `(10 + 5) * 2` | `10 5 + 2 *` | 30 |
| `100 / 5` | `100 5 /` | 20 |
| `2 ^ 3` | `2 3 ^` | 8 |
| `10 - 20` | `10 20 -` | -10 |
| `3.5 * 2` | `3.5 2 *` | 7 |

`8 / 0` reports division by zero. Expressions such as `2 + * 3`, `(2 + 3`, and `2 + a` are rejected with an error.

## Complexity

For an expression with `n` tokens, conversion and evaluation each take **O(n)** time. The operator, postfix, and evaluation stacks use **O(n)** space.

## Requirements

- Node.js and npm
- GCC available as `gcc` on `PATH` (for example, MinGW-w64 GCC on Windows)

## Installation and running

Open PowerShell or a terminal in the project directory:

```powershell
npm install
npm run build
npm start
```

Then open [http://localhost:3000](http://localhost:3000).

The GCC compilation command used by `npm run build` is:

```powershell
gcc -std=c11 -Wall -Wextra main.c -o stackcalc.exe -lm
```

You can also run the C calculator directly:

```powershell
.\stackcalc.exe "(10 + 5) * 2"
```

The C program writes a JSON response containing the postfix expression, result, and stack trace to standard output. Errors are written to standard error and return a non-zero exit code. The backend passes the expression as a process argument with shell execution disabled.

## Team members

- Member 1: ____________________
- Member 2: ____________________
- Member 3: ____________________

## AI usage

AI-assisted development activities and verification status are recorded in [AI_USAGE_LOG.md](./AI_USAGE_LOG.md).

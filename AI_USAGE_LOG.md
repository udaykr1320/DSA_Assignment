# AI Usage Log

## 2026-12-02 — Initial implementation

- **AI tool used:** Copilot SDK in VS Code.
- **Prompt or task summary:** Build the requested beginner-friendly StackCalc expression calculator with a C stack engine, Express backend, browser interface, README, and this activity log.
- **Files created or modified:** `index.html`, `style.css`, `script.js`, `main.c`, `server.js`, `package.json`, `README.md`, `AI_USAGE_LOG.md`, `.gitignore`.
- **AI contribution:** Implemented infix-to-postfix conversion and postfix evaluation in C, manual stack operations, validation and error reporting, execution-step capture, safe argument-based process spawning in Node, frontend interaction and stack trace rendering, setup documentation, and ignore rules.
- **Manual modifications:** None reported at the time this log was generated.
- **Testing performed:** Compiled `main.c` with GCC using `-std=c11 -Wall -Wextra`. Ran all seven requested valid expressions plus precedence, unary-sign, exponent-associativity, and modulo cases. Checked division by zero, malformed syntax, unbalanced parentheses, invalid characters, adjacent values, and empty parentheses.
- **Verification status:** C build and direct expression/error checks passed.

## 2026-12-02 — Integration verification

- **AI tool used:** Copilot SDK in VS Code.
- **Prompt or task summary:** Verify the complete calculator build and HTTP connection from the browser-facing Express server to the C calculation program.
- **Files created or modified:** `main.c` (postfix-output buffer sized for unary tokens), `AI_USAGE_LOG.md` (verification update).
- **AI contribution:** Corrected the maximum postfix display buffer size after reviewing the maximum expansion of unary operator names; built the C program and exercised the live HTTP service.
- **Manual modifications:** None reported at the time this log was generated.
- **Testing performed:** Rebuilt with GCC warnings enabled; verified the served index and frontend script (HTTP 200), valid calculation response and five stack trace steps, and division-by-zero response (HTTP 400).
- **Verification status:** C and Express integration checks passed. Browser interaction was not exercised in a graphical browser.

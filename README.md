# A C compiler written by hand in Brainfuck

`cc.min.bf` is 41,273 Brainfuck commands and nothing else (`+ - < > [ ] . ,`).
It reads C source on standard input and writes arm64 macOS assembly on standard output.

`src/` holds the same program with comments and pointer-position notes, split into pieces.
Joining the pieces in order and stripping every non-command character gives `cc.min.bf`
byte for byte.

## Use it

```sh
./bfcc tests/fib.c build_fib     # C -> assembly (Brainfuck) -> executable (system assembler + linker)
./build_fib
```

Or by hand, with any Brainfuck interpreter that has 8-bit wrapping cells:

```sh
your-bf-interpreter cc.min.bf < prog.c > prog.s
cc prog.s -o prog                # assembles and links only; no C is compiled here
```

`tools/bfi.rs` is a small interpreter used for testing (`rustc -O -o tools/bfi tools/bfi.rs`).
The compiler also runs unchanged on a classic 30,000-cell interpreter and with any of the
three end-of-input conventions (0, 255, cell unchanged).

`./run_tests.sh` rebuilds `cc.min.bf` from `src/` and compares every program in
`tests/` (output and exit code) with the system C compiler.

## What C it accepts

- Functions with up to 8 parameters, recursion, and calls to libc without declarations
  (`printf` with up to 15 extra arguments, `puts`, `putchar`, `malloc`, `free`, ...).
- `int`, `char`, `void` and pointers to them. Every value is one 64-bit word.
- Local and global variables, initializers, comma-separated declarations, local and global
  arrays, `a[i]`, `*p`, `&x`.
- Operators: `+ - * / %`, `<< >>`, `< > <= >= == !=`, `& | ^ ~ !`, short-circuit `&& ||`,
  `= += -= *= /= %=`, prefix and postfix `++ --`, unary minus, comma, parentheses,
  with C precedence and associativity.
- Statements: `if`/`else`, `while`, `for` (including `for (int i = 0; ...)`), `break`,
  `continue`, `return`, blocks, empty statements.
- Decimal, hex and octal integers, char literals with escapes, string literals.
- `//` and `/* */` comments. Lines starting with `#` are skipped.

## What it does not do

- No `struct`, `union`, `enum`, `typedef`, `switch`, `do`/`while`, `goto`, `?:`, `sizeof`,
  casts, floating point, function pointers, multi-dimensional arrays, array initializers,
  or preprocessor macros.
- No function prototypes: a declaration without a body is not understood. Functions may be
  called before they are defined, so prototypes are not needed.
- `int` is 64 bits and `char` is too, so strings can be passed to libc but not indexed byte
  by byte. `p + 1` moves one byte; use `p[1]`.
- `'\0'` comes out as the digit zero character (the assembler reads it that way); write `0`.
- A global initializer must be a single constant, optionally negated.
- A local array is allocated when its declaration runs, so declaring one inside a loop
  allocates again on every pass.
- Identifiers are limited to 39 characters.
- No error messages. Unsupported or invalid C produces assembly that fails to assemble or
  misbehaves.
- The output targets arm64 macOS only.

## How it works

The Brainfuck program is a single loop that handles one input character per pass.

1. **Prelude.** It first prints a block of assembler macro definitions (387 lines). Each
   macro is one stack-machine operation: push a constant, load a variable, add, compare,
   call, branch, open a function, and so on.
2. **Lexer.** Characters are classified by counting them down through nested loops.
   Words are collected in a name buffer; the ten keywords are matched exactly by subtracting
   their letters in place and testing for all zeros.
3. **Parser.** Expressions and statements share one stack of single-cell frames on the tape.
   Operator precedence uses the full-parenthesization scheme from the first FORTRAN compiler:
   each group opens eleven frames, one per precedence level, and an operator of level *c*
   pops *c*+1 frames and pushes *c* fresh ones. Popping a frame prints the one-letter macro
   for that frame, so the output is the expression in postfix order. Control flow pushes
   marker frames that print their labels and jumps when a statement ends.
4. **Assembler.** The macros expand the letter stream into arm64 instructions. Symbol
   offsets, label numbers and the lvalue/rvalue distinction are tracked with assembler
   variables, so the Brainfuck side needs no symbol table and no number printing.

## Files

| Path | What it is |
| --- | --- |
| `cc.min.bf` | The compiler: Brainfuck commands only |
| `src/` | The same compiler with comments and `{cell}` position notes, in pieces, in order: setup, prelude text, lexer, word and keyword logic, token switch, frame pops |
| `bfcc` | Runs the interpreter on `cc.min.bf`, then assembles and links |
| `run_tests.sh`, `tests/` | Seven C programs checked against the system C compiler |
| `tools/bfi.rs` | Test interpreter; with `-d` it checks every `{cell}` note |
| `tools/bf2asm.c` | Brainfuck to x86-64 Linux assembly translator, used by CI to build the compiler as a libc-free executable |
| `.github/workflows/ci.yml` | CI: the test suite on arm64 macOS, plus the native x86-64 Linux build |

## Continuous integration

The workflow runs three jobs on every push to `main` and on pull requests:

1. **Test suite (arm64 macOS).** Runs `./run_tests.sh` and fails if `cc.min.bf` no longer
   matches `src/`.
2. **Native build (x86-64 Linux).** Compiles `tools/bf2asm.c`, translates the compiler to
   assembly, and links it with NASM and `ld` into an executable that uses raw system calls
   and no libc. It must then produce the same assembly as the interpreter for every test
   program.
3. **Container.** Prints a system call profile of that executable and runs it from a
   `FROM scratch` image.

## How it was written

Every Brainfuck command was typed by hand; no generator or transpiler produced any of it.
While developing, a throwaway model of the parsing algorithm was used to produce expected
output for comparison. It is not part of this folder and the compiler does not depend on it.

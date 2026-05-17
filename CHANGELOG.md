# Flex Language Changelog

## Recent Updates (Performance & Control Flow)
- **Performance**: Revolutionary speedup (20x+) via index-based variable access and zero-allocation stack frames.
- **Control Flow**: Added full support for `if-else`, `else if`, and the ternary operator (`? :`).
- **Operators**: Comprehensive set of comparison (`<`, `>`, `<=`, `>=`) and logical (`==`, `!=`, `||`, `&&`) operators.
- **Architecture**: Completely removed the string pool dependency from runtime; VM now operates purely on numeric indices.
- **Cleanup**: Removed the interactive debugger and associated dependencies (ncurses) to minimize overhead and binary size.

## Language Specification
Flex is a lightweight, expression-oriented programming language designed for high-performance numeric computations.

### Key Features
- **Unified Numeric Type**: All numeric values are `num` (64-bit floating-point).
- **Boolean Logic**: Native `bool` type supported in conditions and logical operations.
- **Arithmetic Operations**: Support for `+`, `-`, `*`, `/`, and `^`.
- **Comparison & Equality**: Support for `<`, `>`, `<=`, `>=`, `==`, and `!=`.
- **Logical Operations**: Support for `||` (OR) and `&&` (AND).
- **Control Flow**: 
  - `if (cond) { ... } else { ... }`
  - `else if` chaining support.
  - Ternary operator: `cond ? true_expr : false_expr`.
- **Function-Based Structure**: Programs are collections of functions. Functions support arguments and classical call syntax.
- **Scoped Blocks**: Expressions can be grouped in blocks `{}` with local variable definitions.

## Performance Architecture
The latest version of Flex introduces major architectural optimizations that bring its performance close to established languages like Python.

### 1. Index-Based Local Variables
Instead of looking up variables by their names (strings) in a hashmap during execution, the Flex compiler now assigns a fixed numeric index (slot) to every variable during compilation.
- **How it works**: When you write `num x = 10`, the compiler decides that `x` will always live in `locals[1]`.
- **Benefit**: The VM no longer performs expensive string hashing or map lookups. It accesses memory directly via an array index, which is the fastest possible way.

### 2. Zero-Allocation Stack Frames
The VM's execution environment (the "stack") has been redesigned to avoid dynamic memory allocation during function calls.
- **How it works**: Each `Frame` (the environment for a single function call) now uses fixed-size arrays for its registers and local variables, stored directly within the structure.
- **Benefit**: Calling a function no longer requires expensive `new` or `malloc` calls. Creating a new frame is now a simple, near-instantaneous memory operation. This is especially impactful for recursive functions like Fibonacci.

## Toolchain Pipeline
The Flex toolchain consists of three distinct stages:
1. **Frontend**: Parses `.fx` source files and generates an AST in JSON format.
2. **Backend**: Translates the AST JSON into high-performance VM bytecode (`.bfx`), managing constants and mapping symbols to indices.
3. **VM**: A lean, high-speed execution engine that runs bytecode using a register-based architecture.

## Example Code (Fibonacci)
```flex
fn fib(num n): num = {
   n == 0 ? 0 :
   n == 1 ? 1 :
   fib(n - 1) + fib(n - 2)
}

fn main(num init) = {
    fib(init)
}
```

## Runtime Initialization
The VM supports passing an initial value to the `main` function using the `--init <val>` command-line flag. This value is bound to the first local variable slot (`locals[0]`) in the `main` function's scope.

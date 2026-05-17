# Flex Language Changelog

## Recent Updates (Tests & Code Quality)
- **Frontend**: Robust test suite with 20+ cases (Hspec); fixed `^` operator associativity.
- **VM/Backend**: Upgraded to C++20 and refactored for performance and modularity.
- **Unified Tooling**: New `make test` command in the root Makefile.
- **Quality**: Exhaustive cleanup of unused code and standardized formatting across the repository.

## Language Specification
Flex is a lightweight, expression-oriented programming language designed for high-performance numeric computations.

### Key Features
- **Unified Numeric Type**: All numeric values are `num` (64-bit floating-point).
- **Arithmetic Operations**: Support for Addition (`+`), Subtraction (`-`), Multiplication (`*`), Division (`/`), and Power (`^`).
- **Function-Based Structure**: Programs are collections of functions. Functions support arguments and classical call syntax (e.g., `func(arg1, arg2)`).
- **Entry Point**: The top-level execution starts at the `main` function, which enforces a mandatory `num init` argument.
- **Scoped Blocks**: Expressions can be grouped in blocks `{}` with local variable definitions.
- **Variable Management**: Support for variable declaration, definition, and redefinition with compile-time validation.

## Toolchain Pipeline
The Flex toolchain consists of three distinct stages:
1. **Frontend**: Parses `.fx` source files and generates an AST in JSON format.
2. **Backend**: Translates the AST JSON into optimized VM bytecode (`.bfx`), managing memory via string, constant, and function pools.
3. **VM**: Executes the bytecode in a register-based environment supporting call frames.

## Example Code
```flex
fn add(num a, num b) = a + b

fn main(num init) = {
    num res = add(init, 20)
    res
}
```

## Runtime Initialization
The VM supports passing an initial value to the `main` function using the `--init <val>` command-line flag. This value is bound to the `init` argument in the `main` function's local scope.

## Interactive Debugging
Flex provides a powerful TUI (Text User Interface) debugger. It allows developers to inspect the state of the machine at every instruction, providing full disassembly of the bytecode and live monitoring of register and variable changes. This ensures high visibility into the execution flow of Flex programs.

# Flex Language Changelog

## Language Specification
Flex is a lightweight, expression-oriented programming language designed for high-performance numeric computations.

### Key Features
- **Unified Numeric Type**: All numeric values are `num` (64-bit floating-point).
- **Arithmetic Operations**: Support for Addition (`+`), Subtraction (`-`), Multiplication (`*`), Division (`/`), and Power (`^`).
- **Function-Based Structure**: Programs are collections of functions; top-level code must be wrapped in a function (usually `main`).
- **Scoped Blocks**: Expressions can be grouped in blocks `{}` with local variable definitions.
- **Variable Management**: Support for variable declaration, definition, and redefinition with compile-time validation.

## Toolchain Pipeline
The Flex toolchain consists of three distinct stages:
1. **Frontend**: Parses `.fx` source files and generates an AST in JSON format.
2. **Backend**: Translates the AST JSON into optimized VM bytecode (`.bfx`), managing memory via string and constant pools.
3. **VM**: Executes the bytecode in a register-based environment.

## Example Code
```flex
fn main = {
    num salary = 4500
    num tax_rate = 0.19
    num tax_amount = salary * tax_rate
    salary - tax_amount
}
```

## Interactive Debugging
Flex provides a powerful TUI (Text User Interface) debugger. It allows developers to inspect the state of the machine at every instruction, providing full disassembly of the bytecode and live monitoring of register and variable changes. This ensures high visibility into the execution flow of Flex programs.

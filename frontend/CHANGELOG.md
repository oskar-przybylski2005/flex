# Frontend Changelog

## Overview
The Flex Frontend is responsible for lexical analysis and parsing of the Flex source code (`.fx`). It is implemented in Haskell using the `megaparsec` and `parser-combinators` libraries.

## Language Structure
Flex follows a function-centric structure:
- **Function Definitions**: Code resides within functions declared using `fn <name>(<type> <arg1>, ...) = <expression>`. Optional parentheses are supported for zero-argument functions.
- **Entry Point**: A `main` function is required for the program to be executable by the VM, and it must have exactly one argument: `num init`.
- **Function Calls**: Classical syntax is used for function invocations (e.g., `func(arg1, arg2)`).

## Testing and Code Quality
The frontend includes a comprehensive test suite implemented with **Hspec**.

### Coverage
- **Unit Tests**: Granular validation of internal parsers in `ParserExpr`, `Parser`, and `ParserCommon`.
- **Expression Parsing**: Verification of operator precedence and associativity (notably fixing exponentiation to be right-associative).
- **Program Integrity**: Integration tests for multi-function programs and comment handling.

### Tooling
- **Hspec Discovery**: Automatic test module detection.
- **Cabal Integration**: Standardized `cabal test` workflow.
- **Linting**: Significant cleanup of unused imports and code formatting.

## AST (Abstract Syntax Tree)
The parser transforms raw source code into a structured AST defined in `src/AST.hs`:
- **Program**: A simplified list of `Fn` (Function) definitions.
- **Fn**: Represents a function definition, containing a name, a list of `Arg` (arguments), and a body `Expr`.
- **Stmt**: Statements within code blocks (Variable Definitions, Redefinitions).
- **Expr**: Expressions including arithmetic operations (`Add`, `Sub`, `Mul`, `Div`, `Pow`), variable access (`EVar`), function calls (`ECall`), and code blocks.
- **Data Types**: The language utilizes a unified `num` type.

## Data Exchange
... (rest of the file remains the same)
The result of the parsing process is serialized into a JSON format using the `aeson` library. This JSON file (typically named `ast_*.json`) serves as the intermediate representation passed to the Backend for bytecode generation. This decoupling allows for independent development of the frontend and backend components.

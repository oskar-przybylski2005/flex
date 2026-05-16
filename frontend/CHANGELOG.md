# Frontend Changelog

## Overview
The Flex Frontend is responsible for lexical analysis and parsing of the Flex source code (`.fx`). It is implemented in Haskell using the `megaparsec` and `parser-combinators` libraries.

## Language Structure
Flex follows a function-centric structure:
- **Function Definitions**: All code must reside within functions declared using the `fn <name> = <expression>` syntax.
- **Entry Point**: A `main` function is required for the program to be executable by the VM.

## AST (Abstract Syntax Tree)
The parser transforms raw source code into a structured AST defined in `src/AST.hs`:
- **Program**: A simplified list of `Fn` (Function) definitions. Top-level expressions have been removed to enforce structural consistency.
- **Stmt**: Statements within code blocks (Variable Definitions, Redefinitions).
- **Expr**: Expressions including arithmetic operations (`Add`, `Sub`, `Mul`, `Div`, `Pow`), variable access, and code blocks.
- **Data Types**: The language utilizes a unified `num` type, internally represented as a double-precision floating-point number.

## Data Exchange
... (rest of the file remains the same)
The result of the parsing process is serialized into a JSON format using the `aeson` library. This JSON file (typically named `ast_*.json`) serves as the intermediate representation passed to the Backend for bytecode generation. This decoupling allows for independent development of the frontend and backend components.

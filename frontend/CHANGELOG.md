# Frontend Changelog

## Overview
The Flex Frontend is responsible for lexical analysis and parsing of the Flex source code (`.fx`). It is implemented in Haskell using the `megaparsec` and `parser-combinators` libraries.

## Language Structure
The language is functional in nature, where programs consist of a series of declarations. Currently, it supports:
- **Function Definitions**: Declared using the `fn <name> = <expression>` syntax.
- **Top-level Expressions**: Immediate expressions evaluated by the environment.

## AST (Abstract Syntax Tree)
The parser transforms raw source code into a structured AST defined in `src/AST.hs`:
- **HLDeclaration**: High-level constructs (Functions, Expressions).
- **Stmt**: Statements within code blocks (Variable Definitions, Redefinitions).
- **Expr**: Expressions including arithmetic operations (`Add`, `Sub`, `Mul`, `Div`), variable access, and code blocks.
- **Data Types**: The language utilizes a unified `num` type, internally represented as a double-precision floating-point number.

## Data Exchange
The result of the parsing process is serialized into a JSON format using the `aeson` library. This JSON file (typically named `ast_*.json`) serves as the intermediate representation passed to the Backend for bytecode generation. This decoupling allows for independent development of the frontend and backend components.

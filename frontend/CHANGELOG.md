# Frontend Changelog

## Language Expansion
### New Operators & Logic
The frontend now supports a comprehensive set of operators:
- **Comparison**: `<`, `>`, `<=`, `>=`.
- **Equality**: `==`, `!=`.
- **Logic**: `||` (OR), `&&` (AND).
All operators follow standard C-style precedence rules.

### Control Flow Syntax
- **If-Else Expressions**: Fully supported with optional `else` blocks.
- **Else-If Chaining**: Added "syntactic sugar" to allow flat `else if` structures without deeply nested braces.
- **Ternary Operator**: Added `cond ? true_expr : false_expr` support, which maps directly to `EIf` in the AST.

## AST & Parser Refinement
### Simplified Statements
- **SExpr**: Introduced a generalized statement type that allows any expression (including `if` blocks and function calls) to be used as a standalone statement.
- **Removal of SCall**: The redundant `SCall` statement has been removed in favor of the more flexible `SExpr`.

### AST Node Updates
- **`EIf`**: New expression node representing conditional branches.
- **`BinOp`**: Expanded with comparison and logical constructors.

## Tooling & Quality
... (rest of the file remains the same)
The frontend ensures that `if-else` branches returning values are type-consistent. It now also correctly handles boolean literals (`true`, `false`) as first-class expressions.

# Backend Changelog

## Code Quality and Modernization
### C++20 Upgrade
The backend has been upgraded to the C++20 standard, leveraging modern language features for better performance and maintainability.

### Refactoring
- **Modularization**: Refactored core components in `Compiler.hpp` and `main.cpp` for improved separation of concerns.
- **Cleanup**: Removal of redundant headers and optimized namespace usage.
- **Type Safety**: Improved loop counters and variable type consistency.

## Compilation Process
The Backend consumes the intermediate AST in JSON format and compiles it into a custom virtual machine bytecode (`.bfx`).
The compilation utilizes a **Two-Pass Strategy**:
1. **Pass 1 (Signature Analysis)**: Scans all function definitions to collect signatures (`FnSig`), including names and arguments, ensuring there are no redefinitions and validating the `main` entry point signature. Functions are assigned sequential IDs.
2. **Pass 2 (Body Compilation)**: Generates bytecode for function bodies. Because all signatures are known, functions can call each other regardless of definition order.

## Key Components
### Symbol Management
- **Generic Pool System**: Utilizes a generic `Pool<T>` template for deduplication and ID mapping.
- **String Pool**: Stores unique variable names as null-terminated (`\0`) byte sequences. Note: Function names are no longer stored in the string pool to optimize binary size.
- **Constant Pool**: Stores unique double-precision floating-point numbers.
- **Function Pool**: Stores the execution entry points (`code_offset`) for each function, indexed by their assigned sequential ID.

### Semantic Analysis
- **Variable Validation**: The compiler tracks defined variables using an `unordered_set`, repopulated per function based on its signature and local declarations. It throws a `runtime_error` on undefined variable usage.
- **Main Signature Enforcement**: Strictly enforces that the `main` function has exactly one argument: `num init`.

### Instruction Generation
The compiler targets a register-based architecture with 256 available registers (`r0`-`r255`).
- **Function Calls**: Implemented via a "pre-filled frame" convention. The Caller evaluates arguments and emits `ARG` instructions to populate the Callee's variable scope before issuing a `CALL <fn_id> <target_reg>`.
- **Returns**: Functions implicitly return the value located in `r0` by emitting a `RET` instruction at the end of their body.

## Binary Format (.bfx)
The output is a structured binary file consisting of four main sections:
1. **Header**: Five 32-bit unsigned integers (`uint32_t`):
   - `main_pc`: The explicit entry point (instruction index) for the `main` function.
   - `code_offset`: Start of the instruction stream.
   - `func_pool_offset`: Start of the Function Pool.
   - `pool_offset`: Start of the String Pool.
   - `const_offset`: Start of the Constant Pool.
2. **Instruction Stream**: A sequence of 3-byte instructions (`mnemonic`, `operand1`, `operand2`).
3. **Function Pool**: An array of `uint32_t` execution offsets, prefixed by a `uint32_t` count.
4. **Data Pools**: String Pool (null-terminated) and Constant Pool (8-byte `double` values).

## Offset Calculation
Offsets are calculated during the emission phase based on the size of the instruction list and the accumulated length of the string pool, ensuring the VM can seek directly to the required data.

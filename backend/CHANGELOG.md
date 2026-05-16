# Backend Changelog

## Compilation Process
The Backend consumes the intermediate AST in JSON format and compiles it into a custom virtual machine bytecode (`.bfx`).

## Key Components
### Symbol Management
- **Generic Pool System**: Replaced manual vector management with a generic `Pool<T>` template. This unified system handles both strings and constants, providing deduplication and 1-byte ID mapping using `unordered_map` for O(1) lookups.
- **String Pool**: Stores unique variable names as null-terminated (`\0`) byte sequences.
- **Constant Pool**: Stores unique double-precision floating-point numbers.

### Semantic Analysis
- **Variable Validation**: The compiler now tracks defined variables using an `unordered_set`. It performs semantic checks to ensure variables are defined before use or redefinition, throwing a `runtime_error` on violations.
- **Function Entry Point**: Specifically searches for a function named `main` as the primary entry point.

### Implementation Details
- **C++20**: The codebase has been updated to the C++20 standard, utilizing modern features like `std::unordered_map::contains` for cleaner lookups.
- **Simplified JSON Parsing**: Optimized AST traversal by simplifying the JSON structure handling.

### Instruction Generation
The compiler performs a recursive descent over the AST expressions. It targets a register-based architecture with 256 available registers (`r0`-`r255`).

## Binary Format (.bfx)
... (rest of the file remains the same)
The output is a structured binary file consisting of three main sections:
1. **Header**: Three 32-bit unsigned integers (`uint32_t`) representing offsets to:
   - `code_offset`: Start of the instruction stream.
   - `pool_offset`: Start of the String Pool.
   - `const_offset`: Start of the Constant Pool.
2. **Instruction Stream**: A sequence of 3-byte instructions. Each instruction consists of:
   - `mnemonic`: 1 byte (e.g., `MOV`, `ADD`, `STORE`).
   - `operand1`: 1 byte (typically a destination register).
   - `operand2`: 1 byte (source register, constant index, or string index).
3. **Data Pools**:
   - **String Pool**: Null-terminated strings.
   - **Constant Pool**: 8-byte `double` values.

## Offset Calculation
Offsets are calculated during the emission phase based on the size of the instruction list and the accumulated length of the string pool, ensuring the VM can seek directly to the required data.

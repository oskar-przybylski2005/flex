# Backend Changelog

## Compilation Process
The Backend consumes the intermediate AST in JSON format and compiles it into a custom virtual machine bytecode (`.bfx`).

## Key Components
### Symbol Management
- **String Pool**: An array of unique strings used for variable names. Strings are stored as null-terminated (`\0`) byte sequences. The compiler assigns a 1-byte index to each unique symbol.
- **Constant Pool**: An array of unique double-precision floating-point numbers. Literals in the source code are extracted and stored here to maintain precision and minimize bytecode size.

### Instruction Generation
The compiler performs a recursive descent over the AST expressions. It targets a register-based architecture with 256 available registers (`r0`-`r255`). The compiler specifically searches for a function named `main` as the primary entry point for execution.

## Binary Format (.bfx)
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

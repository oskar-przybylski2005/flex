# Backend Changelog

## Architectural Shifts
### Index-Based Local Variables
The backend has moved away from string-based variable management. It now performs a **Symbol Mapping Pass** during body compilation:
- **`local_vars`**: A per-function mapping that assigns unique `uint8_t` indices to arguments and local variables.
- **Instruction Mapping**: `LOAD`, `STORE`, and `ARG` instructions now use these numeric indices directly.

### Removal of String Pool
The runtime no longer requires variable names. The string pool has been completely removed from the binary format and the emitter to reduce overhead and binary size.

## Control Flow & Backpatching
The backend now supports complex control flow using a **Backpatching** technique:
- **Jumps**: Added `JMPT` (Jump if True), `JMPF` (Jump if False), and `JMP` (unconditional).
- **If-Else Compilation**: The compiler reserves "placeholder" constants for jump targets and updates them with actual instruction offsets once the blocks are emitted.

## Instruction Set Expansion
Added support for 12+ new instructions including:
- **Comparison**: `LESS`, `MORE`, `LEQ`, `MOQ`.
- **Equality**: `EQ`, `NEQ`.
- **Logic**: `OR`, `AND`.
- **Control**: `JMPT`, `JMPF`, `JMP`.

## Binary Format (.bfx) - Optimized
The binary format has been streamlined:
1. **Header**: Four 32-bit unsigned integers: `main_pc`, `code_offset`, `func_pool_offset`, `const_offset`.
2. **Instruction Stream**: 3-byte instructions.
3. **Function Pool**: Array of entry offsets.
4. **Constant Pool**: Typed values (Type + Data).

## Compilation Process - Updated
1. **Pass 1 (Signature Analysis)**: Collects signatures and pre-assigns indices for arguments in `arg_indices`.
2. **Pass 2 (Body Compilation)**: Assigns indices to local variables and generates optimized bytecode using these indices.

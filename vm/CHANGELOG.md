# Virtual Machine (VM) Changelog

## Performance & Architecture
### Zero-Allocation Stack Frames
The VM has moved to a high-performance stack model where each `Frame` is a fixed-size, contiguous block of memory.
- **Heap-Free Execution**: No dynamic memory allocation (`new`/`vector`) occurs during function calls or recursion.
- **Fixed Layout**: Each frame contains 32 registers (`vregs`) and 32 local variable slots (`locals`) as pre-allocated arrays.

### Index-Based Runtime
The VM has been stripped of its reliance on strings for execution.
- **Symbol Removal**: Local variables are now accessed via direct numeric indices, eliminating expensive hashmap lookups.
- **Binary Speed**: The loader has been simplified to only process instructions, function offsets, and constants.

## Instruction Set Architecture (ISA)
### Control Flow Instructions
- **`JMPT rX, Idx`**: Jump to the constant address `Idx` if register `rX` is true.
- **`JMPF rX, Idx`**: Jump if false.
- **`JMP Idx`**: Unconditional jump.
Note: All jump targets are now stored in the **Constant Pool** for efficient retrieval.

### Operator Support
- Full runtime support for comparison (`LESS`, `MORE`, `LEQ`, `MOQ`), equality (`EQ`, `NEQ`), and boolean logic (`OR`, `AND`).
- Type-safe equality checking (ensuring `num` and `bool` comparisons use appropriate union members).

## Tooling & Build System
- **Optimization**: The default build now uses `-O3` optimization level for maximum performance.
- **Simplification**: Removed ncurses-based debugger and associated code to focus on a lean, high-speed execution engine.
- **Binary Format**: Updated to a 4-offset header (main_pc, code, functions, constants).

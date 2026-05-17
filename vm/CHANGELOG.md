# Virtual Machine (VM) Changelog

## Configuration and Execution Quality
### Centralized Configuration
Introduced a `Config` structure and global object in `structs.hpp` to manage runtime flags like `--init` and `--debug`.

### C++20 and Optimization
- **Modern Standards**: Upgraded to C++20.
- **Local Optimization**: The execution loop now utilizes local references for registers and variables, reducing lookup overhead.
- **Robust CLI**: Enhanced CLI argument parsing with better error reporting for invalid options.

## Runtime Environment
The Flex VM is a register-based execution engine designed to process `.bfx` bytecode. 
- **Call Frames**: Execution is scoped within `Frame` objects, each containing its own 256 virtual registers (`vregs`) and local variables hashmap (`variables`). The VM manages a stack of these active frames.
- **Function Pool**: Fast O(1) function invocation is supported via a pre-loaded table mapping sequential function IDs to instruction offsets.

## Execution Model
The VM follows a standard Fetch-Decode-Execute cycle:
1. **Fetch**: Reads the 3-byte instruction pointed to by the Program Counter (PC).
2. **Decode**: Extracts the mnemonic and operands.
3. **Execute**: Performs the operation (arithmetic, memory access, or control flow).

### Function Calling Convention ("Pre-filled Frames")
The VM implements an optimized calling convention:
- **`ARG` Instruction**: Evaluates arguments and pushes them into a `pending_frame`'s variable map under the designated argument name.
- **`CALL` Instruction**: Pushes the current PC and return target register to the `call_stack`, activates the `pending_frame` as the new execution context, and jumps to the target function's offset (resolved directly from the Function Pool).
- **`RET` Instruction**: Retrieves the return value from `r0` of the current frame, discards the frame, and writes the value to the caller's target register before restoring the PC.

## Initialization
The VM automatically seeks the explicit `main` entry point defined in the `.bfx` header to begin execution. The user can pass an initial argument to the `main` function using the `--init <val>` flag.

## Debugger Support
The VM includes an integrated interactive debugger based on the `ncurses` library.
### Compilation
To enable the debugger, the VM must be compiled with the `DEBUGGER=1` flag:
```bash
make -C vm DEBUGGER=1
```
### Usage
To start the VM in interactive mode, use the `--debug` flag:
```bash
./flex-vm <program.bfx> --debug
```
The debugger provides a real-time view of:
- **Registers**: Current values of `r0`-`r255`.
- **Variables**: State of the internal symbol hashmap.
- **Disassembly**: Human-readable assembly instructions with resolved constants and symbols.
- **Step Execution**: Single-instruction stepping via keyboard input.

# Virtual Machine (VM) Changelog

## Runtime Environment
The Flex VM is a register-based execution engine designed to process `.bfx` bytecode. It features 256 virtual registers and an internal hashmap for variable storage, enabling dynamic symbol resolution during runtime.

## Execution Model
The VM follows a standard Fetch-Decode-Execute cycle:
1. **Fetch**: Reads the 3-byte instruction pointed to by the Program Counter (PC).
2. **Decode**: Extracts the mnemonic and operands.
3. **Execute**: Performs the operation (arithmetic, memory access, or register movement).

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

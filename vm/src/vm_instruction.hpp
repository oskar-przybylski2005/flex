#pragma once

#include <cstdint>

enum MNEMONIC {
    MOV,
    ADD,
    SUB,
    MUL,
    DIV,
		POW,
    LOAD,
    STORE,
    ARG,
    CALL,
    RET,
    INVALID
};

typedef struct {
    uint8_t mnemonic;
    uint8_t operand1;
    uint8_t operand2;
} vm_instruction;

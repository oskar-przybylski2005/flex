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
    LESS,
    MORE,
    LEQ,
    MOQ,
    EQ,
    NEQ,
    OR,
    AND,
    JMPT,
    JMPF,
    JMP,
    INVALID
};

typedef struct {
    uint8_t mnemonic;
    uint8_t operand1;
    uint8_t operand2;
} vm_instruction;

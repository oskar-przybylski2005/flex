#pragma once

#include <cstdint>
#include "json.hpp"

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

enum Type {
    NUM,
    BOOL,
    VOID,
    UNKNOWN,
};

NLOHMANN_JSON_SERIALIZE_ENUM( Type, {
    {UNKNOWN, nullptr},
    {NUM, "num"},
    {BOOL, "bool"},
    {VOID, "void"},
});

NLOHMANN_JSON_SERIALIZE_ENUM( MNEMONIC, {
    {INVALID, nullptr},
    {MOV, "MOV"},
    {ADD, "Add"},
    {SUB, "Sub"},
    {MUL, "Mul"},
    {DIV, "Div"},
    {POW, "Pow"},
    {LOAD, "Load"},
		{STORE, "Store"},
    {ARG, "ARG"},
    {CALL, "CALL"},
    {RET, "RET"},
    {LESS, "Less"},
    {MORE, "More"},
    {LEQ, "Leq"},
    {MOQ, "Moq"},
    {EQ, "Eq"},
    {NEQ, "Neq"},
    {OR, "Or"},
    {AND, "And"},
    {JMPT, "JMPT"},
    {JMPF, "JMPF"},
    {JMP, "JMP"}
})

typedef struct {
  uint8_t mnemonic;
  uint8_t operand1;
  uint8_t operand2;
} vm_instruction;

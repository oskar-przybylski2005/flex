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
	INVALID
};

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
    {RET, "RET"}
})

typedef struct {
  uint8_t mnemonic;
  uint8_t operand1;
  uint8_t operand2;
} vm_instruction;

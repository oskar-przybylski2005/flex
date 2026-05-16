#pragma once

#include "vm_instruction.hpp"
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

class VM {
public:
  VM() : vregs(256, 0.0), pc(0) {}

  void load(const string &filename) {
    ifstream file(filename, ios::binary);
    if (!file.is_open())
      throw runtime_error("Could not open binary file: " + filename);

    uint32_t code_offset, pool_offset, const_offset;
    file.read(reinterpret_cast<char *>(&code_offset), sizeof(uint32_t));
    file.read(reinterpret_cast<char *>(&pool_offset), sizeof(uint32_t));
    file.read(reinterpret_cast<char *>(&const_offset), sizeof(uint32_t));

    // Instructions
    file.seekg(code_offset);
    size_t num_instructions = (pool_offset - code_offset) / 3;
    instructions.clear();
    for (size_t i = 0; i < num_instructions; ++i) {
      vm_instruction instr;
      instr.mnemonic = (uint8_t)file.get();
      instr.operand1 = (uint8_t)file.get();
      instr.operand2 = (uint8_t)file.get();
      instructions.push_back(instr);
    }

    // String Pool
    file.seekg(pool_offset);
    string_pool.clear();
    string current_string;
    char ch;
    while (file.tellg() < const_offset && file.get(ch)) {
      if (ch == '\0') {
        string_pool.push_back(current_string);
        current_string.clear();
      } else {
        current_string += ch;
      }
    }

    // Constant Pool
    file.seekg(const_offset);
    constant_pool.clear();
    double d;
    while (file.read(reinterpret_cast<char *>(&d), sizeof(double))) {
      constant_pool.push_back(d);
    }
  }

  bool is_finished() const { return pc >= instructions.size(); }

  void step() {
    if (is_finished()) return;
    execute(instructions[pc++]);
  }

  double run() {
    cout << "[VM] Loaded " << instructions.size() << " instructions." << endl;
    cout << "[VM] Loaded " << string_pool.size() << " symbols." << endl;
    cout << "[VM] Loaded " << constant_pool.size() << " constants." << endl;
    cout << "[VM] Starting execution..." << endl;

    while (!is_finished()) {
      step();
    }
    cout << "[VM] Result (r0): " << vregs[0] << endl;
    return vregs[0];
  }

#ifdef DEBUGGER
  const vector<vm_instruction>& get_instructions() const { return instructions; }
  const vector<double>& get_vregs() const { return vregs; }
  const unordered_map<string, double>& get_variables() const { return variables; }
  const vector<string>& get_string_pool() const { return string_pool; }
  const vector<double>& get_constant_pool() const { return constant_pool; }
  size_t get_pc() const { return pc; }
#endif

private:
  vector<vm_instruction> instructions;
  unordered_map<string, double> variables;
  vector<string> string_pool;
  vector<double> constant_pool;
  vector<double> vregs;
  size_t pc;

  void execute(vm_instruction instr) {
    switch (instr.mnemonic) {
    case MOV:
      if (instr.operand2 < constant_pool.size()) {
        vregs[instr.operand1] = constant_pool[instr.operand2];
      }
      break;
    case ADD:
      vregs[instr.operand1] += vregs[instr.operand2];
      break;
    case SUB:
      vregs[instr.operand1] -= vregs[instr.operand2];
      break;
    case MUL:
      vregs[instr.operand1] *= vregs[instr.operand2];
      break;
    case DIV:
      if (vregs[instr.operand2] != 0)
        vregs[instr.operand1] /= vregs[instr.operand2];
      break;
    case POW:
      vregs[instr.operand1] = pow(vregs[instr.operand1], vregs[instr.operand2]);
      break;
    case LOAD:
      if (instr.operand2 < string_pool.size())
        vregs[instr.operand1] = variables[string_pool[instr.operand2]];
      break;
    case STORE:
      if (instr.operand2 < string_pool.size())
        variables[string_pool[instr.operand2]] = vregs[instr.operand1];
      break;
    default:
      break;
    }
  }
};

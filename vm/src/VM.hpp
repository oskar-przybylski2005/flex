#pragma once

#include "vm_instruction.hpp"
#include "structs.hpp"
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <stack>
#include <string>
#include <vector>

using namespace std;

extern Config global_config;

class VM {
public:
  VM() : pc(0) {
      frames.emplace_back(); // Global/Initial frame
  }

  void load(const string &filename) {
    ifstream file(filename, ios::binary);
    if (!file.is_open())
      throw runtime_error("Could not open binary file: " + filename);

    uint32_t main_pc, code_offset, func_pool_offset, string_pool_offset, const_pool_offset;
    file.read(reinterpret_cast<char *>(&main_pc), sizeof(uint32_t));
    file.read(reinterpret_cast<char *>(&code_offset), sizeof(uint32_t));
    file.read(reinterpret_cast<char *>(&func_pool_offset), sizeof(uint32_t));
    file.read(reinterpret_cast<char *>(&string_pool_offset), sizeof(uint32_t));
    file.read(reinterpret_cast<char *>(&const_pool_offset), sizeof(uint32_t));

    // Instructions
    file.seekg(code_offset);
    size_t num_instructions = (func_pool_offset - code_offset) / 3;
    instructions.clear();
    for (size_t i = 0; i < num_instructions; ++i) {
      vm_instruction instr;
      instr.mnemonic = (uint8_t)file.get();
      instr.operand1 = (uint8_t)file.get();
      instr.operand2 = (uint8_t)file.get();
      instructions.push_back(instr);
    }

    // Function Pool
    file.seekg(func_pool_offset);
    uint32_t num_funcs;
    file.read(reinterpret_cast<char *>(&num_funcs), sizeof(uint32_t));
    function_pool.resize(num_funcs);
    file.read(reinterpret_cast<char *>(function_pool.data()), num_funcs * sizeof(uint32_t));

    // String Pool
    file.seekg(string_pool_offset);
    string_pool.clear();
    string current_string;
    char ch;
    while (file.tellg() < const_pool_offset && file.get(ch)) {
      if (ch == '\0') {
        string_pool.push_back(current_string);
        current_string.clear();
      } else {
        current_string += ch;
      }
    }

    // Constant Pool
    file.seekg(const_pool_offset);
    constant_pool.clear();
    double d;
    while (file.read(reinterpret_cast<char *>(&d), sizeof(double))) {
      constant_pool.push_back(d);
    }

    // Start at main
    pc = main_pc;
  }

  bool is_finished() const { return pc >= instructions.size(); }

  void step() {
    if (is_finished()) return;
    execute(instructions[pc++]);
  }

  double run() {
    cout << "[VM] Loaded " << instructions.size() << " instructions." << endl;
    cout << "[VM] Loaded " << function_pool.size() << " functions." << endl;
    cout << "[VM] Loaded " << string_pool.size() << " symbols." << endl;
    cout << "[VM] Loaded " << constant_pool.size() << " constants." << endl;
    cout << "[VM] Starting execution..." << endl;

    frames.back().variables["init"] = global_config.init_value;

    while (!is_finished()) {
      step();
    }
    cout << "[VM] Result (r0): " << frames.back().vregs[0] << endl;
    return frames.back().vregs[0];
  }

private:
  vector<vm_instruction> instructions;
  vector<string> string_pool;
  vector<double> constant_pool;
  vector<uint32_t> function_pool;
  
  vector<Frame> frames;
  stack<CallInfo> call_stack;
  size_t pc;

  // Frame to be prepared for the next call
  Frame pending_frame;

  void execute(vm_instruction instr) {
		Frame& current_frame = frames.back();
		vector<double>& current_vregs = current_frame.vregs;
		unordered_map<string, double>& current_variables = current_frame.variables;
		uint8_t op1 = instr.operand1;
		uint8_t op2 = instr.operand2;

    switch (instr.mnemonic) {
    case MOV:
      if (op2 < constant_pool.size()) {
        current_vregs[op1] = constant_pool[op2];
      }
      break;
    case ADD:
      current_vregs[op1] += current_vregs[op2];
      break;
    case SUB:
      current_vregs[op1] -= current_vregs[op2];
      break;
    case MUL:
      current_vregs[op1] *= current_vregs[op2];
      break;
    case DIV:
      if (current_vregs[op2] != 0)
        current_vregs[op1] /= current_vregs[op2];
      break;
    case POW:
      current_vregs[op1] = pow(current_vregs[op1], current_vregs[op2]);
      break;
    case LOAD:
      if (op2 < string_pool.size())
        current_vregs[op1] = current_variables[string_pool[op2]];
      break;
    case STORE:
      if (op2 < string_pool.size())
        current_variables[string_pool[op2]] = current_vregs[op1];
      break;
    case ARG:
      if (op2 < string_pool.size())
        pending_frame.variables[string_pool[op2]] = current_vregs[op1];
      break;
    case CALL:
      if (op1 < function_pool.size()) {
          call_stack.push({pc, op2});
          frames.push_back(std::move(pending_frame));
          pending_frame = Frame(); // Reset for next call
          pc = function_pool[op1];
      }
      break;
    case RET:
      if (!call_stack.empty()) {
          double result = current_vregs[0];
          CallInfo info = call_stack.top();
          call_stack.pop();
          frames.pop_back();
          frames.back().vregs[info.target_reg] = result;
          pc = info.return_pc;
      } else {
          pc = instructions.size(); // End execution if main returns
      }
      break;
    default:
      break;
    }
  }
};

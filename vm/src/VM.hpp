#pragma once

#include "vm_instruction.hpp"
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <stack>

using namespace std;

struct Frame {
    vector<double> vregs;
    unordered_map<string, double> variables;

    Frame() : vregs(256, 0.0) {}
};

struct CallInfo {
    size_t return_pc;
    uint8_t target_reg;
};

class VM {
public:
  VM() : pc(0) {
      frames.emplace_back(); // Global/Initial frame
  }

  void load(const string &filename) {
    ifstream file(filename, ios::binary);
    if (!file.is_open())
      throw runtime_error("Could not open binary file: " + filename);

    uint32_t main_pc, code_offset, func_pool_offset, pool_offset, const_offset;
    file.read(reinterpret_cast<char *>(&main_pc), sizeof(uint32_t));
    file.read(reinterpret_cast<char *>(&code_offset), sizeof(uint32_t));
    file.read(reinterpret_cast<char *>(&func_pool_offset), sizeof(uint32_t));
    file.read(reinterpret_cast<char *>(&pool_offset), sizeof(uint32_t));
    file.read(reinterpret_cast<char *>(&const_offset), sizeof(uint32_t));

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

    // Start at main
    pc = main_pc;
  }

  bool is_finished() const { return pc >= instructions.size(); }

  void step() {
    if (is_finished()) return;
    execute(instructions[pc++]);
  }

  double run(double init_val = 0.0) {
    cout << "[VM] Loaded " << instructions.size() << " instructions." << endl;
    cout << "[VM] Loaded " << function_pool.size() << " functions." << endl;
    cout << "[VM] Loaded " << string_pool.size() << " symbols." << endl;
    cout << "[VM] Loaded " << constant_pool.size() << " constants." << endl;
    cout << "[VM] Starting execution..." << endl;

    frames.back().variables["init"] = init_val;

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

    switch (instr.mnemonic) {
    case MOV:
      if (instr.operand2 < constant_pool.size()) {
        current_frame.vregs[instr.operand1] = constant_pool[instr.operand2];
      }
      break;
    case ADD:
      current_frame.vregs[instr.operand1] += current_frame.vregs[instr.operand2];
      break;
    case SUB:
      current_frame.vregs[instr.operand1] -= current_frame.vregs[instr.operand2];
      break;
    case MUL:
      current_frame.vregs[instr.operand1] *= current_frame.vregs[instr.operand2];
      break;
    case DIV:
      if (current_frame.vregs[instr.operand2] != 0)
        current_frame.vregs[instr.operand1] /= current_frame.vregs[instr.operand2];
      break;
    case POW:
      current_frame.vregs[instr.operand1] = pow(current_frame.vregs[instr.operand1], current_frame.vregs[instr.operand2]);
      break;
    case LOAD:
      if (instr.operand2 < string_pool.size())
        current_frame.vregs[instr.operand1] = current_frame.variables[string_pool[instr.operand2]];
      break;
    case STORE:
      if (instr.operand2 < string_pool.size())
        current_frame.variables[string_pool[instr.operand2]] = current_frame.vregs[instr.operand1];
      break;
    case ARG:
      if (instr.operand2 < string_pool.size())
        pending_frame.variables[string_pool[instr.operand2]] = current_frame.vregs[instr.operand1];
      break;
    case CALL:
      if (instr.operand1 < function_pool.size()) {
          call_stack.push({pc, instr.operand2});
          frames.push_back(std::move(pending_frame));
          pending_frame = Frame(); // Reset for next call
          pc = function_pool[instr.operand1];
      }
      break;
    case RET:
      if (!call_stack.empty()) {
          double result = current_frame.vregs[0];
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

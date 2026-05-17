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

    uint32_t main_pc, code_offset, func_pool_offset, const_pool_offset;
    file.read(reinterpret_cast<char *>(&main_pc), sizeof(uint32_t));
    file.read(reinterpret_cast<char *>(&code_offset), sizeof(uint32_t));
    file.read(reinterpret_cast<char *>(&func_pool_offset), sizeof(uint32_t));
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

    // Constant Pool
    file.seekg(const_pool_offset);
    constant_pool.clear();
    uint8_t type_tag;
    while (file.read(reinterpret_cast<char *>(&type_tag), 1)) {
      Value v;
      v.type = (Type)type_tag;
      if (v.type == Type::NUM) {
          file.read(reinterpret_cast<char *>(&v.data.num), sizeof(double));
      } else {
          uint8_t b;
          file.read(reinterpret_cast<char *>(&b), 1);
          v.data.b = (b != 0);
          file.seekg(7, ios::cur); // Skip padding
      }
      constant_pool.push_back(v);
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
    cout << "[VM] Loaded " << constant_pool.size() << " constants." << endl;
    cout << "[VM] Starting execution..." << endl;

    frames.back().locals[0] = Value(global_config.init_value);

    while (!is_finished()) {
      step();
    }
    if (frames.back().vregs[0].type == Type::NUM) {
        cout << "[VM] Result (r0): " << frames.back().vregs[0].data.num << endl;
        return frames.back().vregs[0].data.num;
    } else {
        cout << "[VM] Result (r0): " << (frames.back().vregs[0].data.b ? "true" : "false") << endl;
        return frames.back().vregs[0].data.b ? 1.0 : 0.0;
    }
  }

private:
  vector<vm_instruction> instructions;
  vector<Value> constant_pool;
  vector<uint32_t> function_pool;
  
  vector<Frame> frames;
  stack<CallInfo> call_stack;
  size_t pc;

  // Frame to be prepared for the next call
  Frame pending_frame;

  void execute(vm_instruction instr) {
		Frame& current_frame = frames.back();
		uint8_t op1 = instr.operand1;
		uint8_t op2 = instr.operand2;

    switch (instr.mnemonic) {
    case MOV:
      current_frame.vregs[op1] = constant_pool[op2];
      break;
    case ADD:
      current_frame.vregs[op1].data.num += current_frame.vregs[op2].data.num;
      break;
    case SUB:
      current_frame.vregs[op1].data.num -= current_frame.vregs[op2].data.num;
      break;
    case MUL:
      current_frame.vregs[op1].data.num *= current_frame.vregs[op2].data.num;
      break;
    case DIV:
      if (current_frame.vregs[op2].data.num != 0)
        current_frame.vregs[op1].data.num /= current_frame.vregs[op2].data.num;
      break;
    case POW:
      current_frame.vregs[op1].data.num = pow(current_frame.vregs[op1].data.num, current_frame.vregs[op2].data.num);
      break;
    case LESS:
      current_frame.vregs[op1] = Value(current_frame.vregs[op1].data.num < current_frame.vregs[op2].data.num);
      break;
    case MORE:
      current_frame.vregs[op1] = Value(current_frame.vregs[op1].data.num > current_frame.vregs[op2].data.num);
      break;
    case LEQ:
      current_frame.vregs[op1] = Value(current_frame.vregs[op1].data.num <= current_frame.vregs[op2].data.num);
      break;
    case MOQ:
      current_frame.vregs[op1] = Value(current_frame.vregs[op1].data.num >= current_frame.vregs[op2].data.num);
      break;
    case EQ:
      if (current_frame.vregs[op1].type == Type::NUM)
          current_frame.vregs[op1] = Value(current_frame.vregs[op1].data.num == current_frame.vregs[op2].data.num);
      else
          current_frame.vregs[op1] = Value(current_frame.vregs[op1].data.b == current_frame.vregs[op2].data.b);
      break;
    case NEQ:
      if (current_frame.vregs[op1].type == Type::NUM)
          current_frame.vregs[op1] = Value(current_frame.vregs[op1].data.num != current_frame.vregs[op2].data.num);
      else
          current_frame.vregs[op1] = Value(current_frame.vregs[op1].data.b != current_frame.vregs[op2].data.b);
      break;
    case OR:
      current_frame.vregs[op1] = Value(current_frame.vregs[op1].data.b || current_frame.vregs[op2].data.b);
      break;
    case AND:
      current_frame.vregs[op1] = Value(current_frame.vregs[op1].data.b && current_frame.vregs[op2].data.b);
      break;
    case JMPT:
      if (current_frame.vregs[op1].data.b) {
          pc = (size_t)constant_pool[op2].data.num;
      }
      break;
    case JMPF:
      if (!current_frame.vregs[op1].data.b) {
          pc = (size_t)constant_pool[op2].data.num;
      }
      break;
    case JMP:
      pc = (size_t)constant_pool[op2].data.num;
      break;
    case LOAD:
      current_frame.vregs[op1] = current_frame.locals[op2];
      break;
    case STORE:
      current_frame.locals[op1] = current_frame.vregs[op2];
      break;
    case ARG:
      pending_frame.locals[op2] = current_frame.vregs[op1];
      break;
    case CALL:
      if (op1 < function_pool.size()) {
          call_stack.push({pc, op2});
          frames.push_back(pending_frame); // Direct copy of the struct (small enough)
          pending_frame = Frame(); 
          pc = function_pool[op1];
      }
      break;
    case RET:
      if (!call_stack.empty()) {
          Value result = current_frame.vregs[0];
          CallInfo info = call_stack.top();
          call_stack.pop();
          frames.pop_back();
          frames.back().vregs[info.target_reg] = result;
          pc = info.return_pc;
      } else {
          pc = instructions.size(); 
      }
      break;
    default:
      break;
    }
  }
};

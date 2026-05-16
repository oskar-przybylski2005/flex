#pragma once

#include "vm_instruction.hpp"
#include <cstdio>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

class Emiter {
public:
  Emiter() {}

  void emit(vm_instruction instr) { emit_list.push_back(instr); }

  size_t get_size() const { return emit_list.size(); }

  void print_debug(vector<uint32_t>& function_pool, vector<string>& string_pool, vector<double>& constant_pool) {
    printf("--- FUNCTION POOL ---\n");
    for (size_t i = 0; i < function_pool.size(); i++) {
        printf("[%zu]: offset -> %u\n", i, function_pool[i]);
    }
    printf("\n");

    printf("--- STRING POOL ---\n");
    for (size_t i = 0; i < string_pool.size(); i++) {
      printf("[%zu]: %s\n", i, string_pool[i].c_str());
    }
    printf("\n");

    printf("--- CONSTANT POOL ---\n");
    for (size_t i = 0; i < constant_pool.size(); i++) {
      printf("[%zu]: %f\n", i, constant_pool[i]);
    }
    printf("\n");

    printf("MNEMONIC\tOPERAND1\tOPERAND2\n");
    printf("-----------------------------------------------\n");
    for (size_t i = 0; i < emit_list.size(); i++) {
      vm_instruction instr = emit_list.at(i);
      nlohmann::json j = (MNEMONIC)instr.mnemonic;
      string mnemonic = j.get<string>();

      printf("%s\t\t%d\t\t%d", mnemonic.c_str(), instr.operand1,
             instr.operand2);

      if (instr.mnemonic == MOV) {
        if (instr.operand2 < constant_pool.size()) {
          printf(" \t; value: %f", constant_pool[instr.operand2]);
        }
      } else if (instr.mnemonic == LOAD || instr.mnemonic == STORE || instr.mnemonic == ARG) {
        if (instr.operand2 < string_pool.size()) {
          printf(" \t; symbol: %s", string_pool[instr.operand2].c_str());
        }
      }
      printf("\n");
    }
  }

  void write(uint32_t main_pc, vector<uint32_t>& function_pool, vector<string>& string_pool, vector<double>& constant_pool) {

    FILE *output = fopen("out.bfx", "wb");
    if (!output)
      throw runtime_error("Cannot open out.bfx!");

    uint32_t header_size = sizeof(uint32_t) * 5;
    uint32_t code_offset = header_size;
    uint32_t func_pool_offset = code_offset + emit_list.size() * 3;
    uint32_t pool_offset = func_pool_offset + sizeof(uint32_t) + function_pool.size() * sizeof(uint32_t);

    uint32_t const_offset = pool_offset;
    for (const string &s : string_pool)
      const_offset += (s.length() + 1);

    fwrite(&main_pc, sizeof(uint32_t), 1, output);
    fwrite(&code_offset, sizeof(uint32_t), 1, output);
    fwrite(&func_pool_offset, sizeof(uint32_t), 1, output);
    fwrite(&pool_offset, sizeof(uint32_t), 1, output);
    fwrite(&const_offset, sizeof(uint32_t), 1, output);

    for (size_t i = 0; i < emit_list.size(); i++) {
      vm_instruction instr = emit_list.at(i);
      fputc(instr.mnemonic, output);
      fputc(instr.operand1, output);
      fputc(instr.operand2, output);
    }

    uint32_t num_funcs = function_pool.size();
    fwrite(&num_funcs, sizeof(uint32_t), 1, output);
    fwrite(function_pool.data(), sizeof(uint32_t), num_funcs, output);

    for (const string &s : string_pool) {
      fwrite(s.c_str(), 1, s.length() + 1, output);
    }

    for (double d : constant_pool) {
      fwrite(&d, sizeof(double), 1, output);
    }

    fclose(output);
  }

private:
  vector<vm_instruction> emit_list;
};

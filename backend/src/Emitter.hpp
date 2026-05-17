#include "Value.hpp"
#include "vm_instruction.hpp"
#include <cstdio>
#include <stdexcept>
#include <vector>

using namespace std;

class Emiter {
public:
  Emiter() {}

  void emit(vm_instruction instr) { emit_list.push_back(instr); }

  size_t get_size() const { return emit_list.size(); }

  void write(uint32_t main_pc, vector<uint32_t>& function_pool, vector<Value>& constant_pool) {

    FILE *output = fopen("out.bfx", "wb");
    if (!output)
      throw runtime_error("Cannot open out.bfx!");

    uint32_t header_size = sizeof(uint32_t) * 4;
    uint32_t code_offset = header_size;
    uint32_t func_pool_offset = code_offset + emit_list.size() * 3;
    uint32_t const_offset = func_pool_offset + sizeof(uint32_t) + function_pool.size() * sizeof(uint32_t);

    fwrite(&main_pc, sizeof(uint32_t), 1, output);
    fwrite(&code_offset, sizeof(uint32_t), 1, output);
    fwrite(&func_pool_offset, sizeof(uint32_t), 1, output);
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

    for (const Value &v : constant_pool) {
      uint8_t t = (uint8_t)v.type;
      fwrite(&t, 1, 1, output);
      if (v.type == Type::NUM) {
          fwrite(&v.data.num, sizeof(double), 1, output);
      } else {
          uint8_t b = v.data.b ? 1 : 0;
          fwrite(&b, 1, 1, output);
          uint8_t pad[7] = {0};
          fwrite(pad, 1, 7, output);
      }
    }

    fclose(output);
  }

private:
  vector<vm_instruction> emit_list;
};

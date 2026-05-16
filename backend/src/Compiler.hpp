#pragma once

#include "Emitter.hpp"
#include "Pool.hpp"
#include "vm_instruction.hpp"
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_set>

using json = nlohmann::json;
using namespace std;

class Compiler {
public:
  Compiler() {}

  void load(ifstream &file, string filename) {
    this->filename = filename;

    json data = json::parse(file);
    for (json element : data) {
      compile_fn(element);
    }
  }

  bool loaded_main() { return fn_def_set.contains("main"); }

  void save_to_file() {
    emitter.print_debug(string_pool.get_pool_vector(),
                        constant_pool.get_pool_vector());
    emitter.write(string_pool.get_pool_vector(),
                  constant_pool.get_pool_vector());
  }

private:
	// semantic analysis data
  unordered_set<string> fn_def_set;
  unordered_set<string> var_def_set;

	// bytecode data
  Pool<string> string_pool;
  Pool<double> constant_pool;

  string filename;
  Emiter emitter;

  void compile_fn(json data) {
    string name = data[0];
    json body = data[1];

    if (fn_def_set.contains(name))
      cerr << "Function redefinition is not allowed!" << endl;

    compile_expr(body, 0);

    fn_def_set.insert(name);
  }

  void compile_expr(json data, size_t target_reg) {
    string type = data["tag"];
    if (type == "ENum") {
      double val = data["contents"];
      uint8_t id = constant_pool.get_id(val);
      emitter.emit(
          {.mnemonic = MOV, .operand1 = (uint8_t)target_reg, .operand2 = id});
    } else if (type == "EBinOp")
      compile_expr_bin_op(data["contents"], target_reg);
    else if (type == "EVar")
      compile_expr_var(data["contents"], target_reg);
    else if (type == "EBlock")
      compile_expr_block(data["contents"], target_reg);
  }

  void compile_expr_block(json data, size_t target_reg) {
    json stmts_array = data[0];
    json result_expr = data[1];
    for (size_t i = 0; i < stmts_array.size(); i++) {
      compile_stmt(stmts_array[i], target_reg);
    }
    compile_expr(result_expr, target_reg);
  }

  void compile_stmt(json data, size_t target_reg) {
    string type = data["tag"];
    if (type == "SVarDec")
      compile_stmt_svardec(data["contents"]);
    if (type == "SVarDef")
      compile_stmt_svardef(data["contents"], target_reg);
    if (type == "SVarRedef")
      compile_stmt_svarredef(data["contents"], target_reg);
  }

  void compile_stmt_svardef(json data, size_t target_reg) {
    // data[0] to typ (ignorujemy go teraz, bo wszystko to 'num')
    string name = data[1];
    compile_expr(data[2], target_reg);
    uint8_t name_id = string_pool.get_id(name);
    emitter.emit({.mnemonic = STORE,
                  .operand1 = (uint8_t)target_reg,
                  .operand2 = name_id});
		var_def_set.insert(name);
  }

  void compile_stmt_svardec(json data) {
    string name = data[1];
		var_def_set.insert(name);
  }

  void compile_stmt_svarredef(json data, size_t target_reg) {
    string name = data[0];

		if(!var_def_set.contains(name))
			throw runtime_error("using variable that is not defined");

    compile_expr(data[1], target_reg);
    uint8_t name_id = string_pool.get_id(name);
    emitter.emit({.mnemonic = STORE,
                  .operand1 = (uint8_t)target_reg,
                  .operand2 = name_id});
  }

  void compile_expr_var(json data, size_t target_reg) {
    string name = data;

		if(!var_def_set.contains(name))
			throw runtime_error("using variable that is not defined");

    uint8_t name_id = string_pool.get_id(name);
    emitter.emit({.mnemonic = LOAD,
                  .operand1 = (uint8_t)target_reg,
                  .operand2 = name_id});
  }

  void compile_expr_bin_op(json data, size_t target_reg) {
    MNEMONIC mnemonic = data[0].get<MNEMONIC>();
    compile_expr(data[1], target_reg);
    compile_expr(data[2], target_reg + 1);
    emitter.emit({.mnemonic = (uint8_t)mnemonic,
                  .operand1 = (uint8_t)target_reg,
                  .operand2 = (uint8_t)(target_reg + 1)});
  }
};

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
    
    // Pass 1: Analyze signatures
    for (json element : data) {
      analyze_fn_signature(element);
    }

    // Pass 2: Compile bodies
    for (json element : data) {
      compile_fn(element);
    }
  }

  bool loaded_main() { return fn_sigs.contains("main"); }

  void save_to_file() {
    uint32_t main_pc = fn_sigs.contains("main") ? fn_sigs["main"].entry_point : 0;
    emitter.print_debug(function_pool, string_pool.get_pool_vector(),
                        constant_pool.get_pool_vector());
    emitter.write(main_pc, function_pool, string_pool.get_pool_vector(),
                  constant_pool.get_pool_vector());
  }

private:
  struct FnSig {
    string name;
    vector<string> arg_names;
    string filename;
    uint8_t id;
    uint32_t entry_point;
  };

  uint8_t next_fn_id = 0;

	// semantic analysis data
  unordered_map<string, FnSig> fn_sigs;
  unordered_set<string> var_def_set;

	// bytecode data
  Pool<string> string_pool;
  Pool<double> constant_pool;
  vector<uint32_t> function_pool;

  string filename;
  Emiter emitter;

  void analyze_fn_signature(json data) {
    string name = data[0];
    json args = data[1];

    if (fn_sigs.contains(name))
      throw runtime_error("Function redefinition is not allowed: " + name);

    vector<string> arg_names;
    for (auto &arg : args) {
      arg_names.push_back(arg[1]);
    }

    if (name == "main") {
      if (args.size() != 1) {
        throw runtime_error("Function 'main' must have exactly one argument: 'num init'");
      }
      string arg_type = args[0][0];
      string arg_name = args[0][1];
      if (arg_type != "num" || arg_name != "init") {
        throw runtime_error("Function 'main' must have signature: 'fn main(num init)'");
      }
    }

    uint8_t id = function_pool.size();
    function_pool.push_back(0); // Placeholder
    fn_sigs[name] = {name, arg_names, filename, id, 0};
  }

  void compile_fn(json data) {
    string name = data[0];
    json body = data[2];

    uint32_t entry_point = emitter.get_size();
    fn_sigs[name].entry_point = entry_point;
    function_pool[fn_sigs[name].id] = entry_point;

    var_def_set.clear();

    for (auto &arg_name : fn_sigs[name].arg_names) {
      var_def_set.insert(arg_name);
    }

    compile_expr(body, 0);
    emitter.emit({.mnemonic = RET, .operand1 = 0, .operand2 = 0});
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
    else if (type == "ECall")
      compile_expr_call(data["contents"], target_reg);
  }

  void compile_expr_call(json data, size_t target_reg) {
    string fn_name = data[0];
    json args = data[1];

    if (!fn_sigs.contains(fn_name))
      throw runtime_error("Calling undefined function: " + fn_name);

    auto &sig = fn_sigs[fn_name];
    if (args.size() != sig.arg_names.size()) {
      throw runtime_error("Function '" + fn_name + "' expects " +
                         to_string(sig.arg_names.size()) + " arguments, but got " +
                         to_string(args.size()));
    }

    // 1. Prepare arguments using ARG instruction
    for (size_t i = 0; i < args.size(); i++) {
      // Evaluate argument into a temporary register (target_reg + 1)
      compile_expr(args[i], target_reg + 1);
      
      // Emit ARG: operand1 = register with value, operand2 = name_id
      uint8_t name_id = string_pool.get_id(sig.arg_names[i]);
      emitter.emit({.mnemonic = ARG,
                    .operand1 = (uint8_t)(target_reg + 1),
                    .operand2 = name_id});
    }

    // 2. Emit CALL using function ID directly
    emitter.emit({.mnemonic = CALL, .operand1 = sig.id, .operand2 = (uint8_t)target_reg});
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

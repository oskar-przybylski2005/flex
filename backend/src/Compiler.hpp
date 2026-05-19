#pragma once

#include "Emitter.hpp"
#include "ErrorProvider.hpp"
#include "Pool.hpp"
#include "Value.hpp"
#include "vm_instruction.hpp"
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <string>
#include <unordered_map>

using json = nlohmann::json;
using namespace std;

class Compiler {
public:
  Compiler() : error_provider(&filename, &current_fn) {}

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
    uint32_t main_pc =
        fn_sigs.contains("main") ? fn_sigs["main"].entry_point : 0;

    emitter.write(main_pc, function_pool, constant_pool.get_pool_vector());
  }

private:
  struct FnSig {
    string name;
    vector<pair<string, Type>> args; // for type analysis
    unordered_map<string, uint8_t> arg_indices; 
    Type ret_type;
    string filename;
    uint8_t id;
    uint32_t entry_point;
  };

  // semantic analysis data
  //  global data
  unordered_map<string, FnSig> fn_sigs;
  //  function scope data
  unordered_map<string, Type> var_types;
  unordered_map<string, uint8_t> local_vars;
  uint8_t next_local_idx = 0;

  // bytecode data
  Pool<Value> constant_pool;
  vector<uint32_t> function_pool;

  // error provider data
  string filename;
  string current_fn;
  ErrorProvider error_provider;

  Emiter emitter;

  void analyze_fn_signature(json data) {
    string name = data[0];
    current_fn = name;
    json args = data[1];
    Type ret_type = data[2];
    unknown_type_guard(data[2]);

    if (fn_sigs.contains(name))
      error_provider.general_error("Function redefinition is not allowed: " +
                                   name);

    vector<pair<string, Type>> typed_args;
    unordered_map<string, uint8_t> arg_indices;
    uint8_t arg_idx_counter = 0;
    for (auto &arg : args) {
      Type type = arg[0];

      unknown_type_guard(arg[0]);
      void_type_guard(arg[0]);

      typed_args.push_back({arg[1], type});
      arg_indices[arg[1]] = arg_idx_counter++;
    }

    if (name == "main") {
      if (args.size() != 1) {
        error_provider.general_error(
            "Function 'main' must have exactly one argument: 'num init'");
      }
      Type arg_type = args[0][0];
      string arg_name = args[0][1];
      if (arg_type != NUM || arg_name != "init" || ret_type != NUM) {
        error_provider.general_error(
            "Function 'main' must have signature: 'fn main(num init): num'");
      }
    }

    uint8_t id = function_pool.size();
    function_pool.push_back(0); // Placeholder for function offset (entry point)
                                // will be filled while compiling funciton body
    fn_sigs[name] = {name, typed_args, arg_indices, ret_type, filename, id, 0};
  }

  void compile_fn(json data) {
    string name = data[0];
    current_fn = name;
    json body = data[3];

    uint32_t entry_point = emitter.get_size();
    fn_sigs[name].entry_point = entry_point;
    function_pool[fn_sigs[name].id] = entry_point;

    // preparing env
    var_types.clear();
    local_vars.clear();
    next_local_idx = 0;

    for (auto &arg : fn_sigs[name].args) {
      var_types[arg.first] = arg.second;
      local_vars[arg.first] = next_local_idx++;
    }

    Type ret_type = compile_expr(body, 0);
    Type expected_ret_type = fn_sigs[name].ret_type;

    // ret type validation
    if (expected_ret_type == VOID) {
      if (ret_type != VOID) {
        error_provider.general_error(
            "Function declared as 'void' cannot return a value");
      }
    } else {
      if (ret_type != expected_ret_type) {
        error_provider.type_mismatch(expected_ret_type, ret_type,
                                     "return statement");
      }
    }

    emitter.emit({.mnemonic = RET, .operand1 = 0, .operand2 = 0});
  }

  Type compile_expr(json data, size_t target_reg) {
    string tag = data["tag"];
    if (tag == "ENum") {
      double val = data["contents"];
      uint8_t id = constant_pool.get_id(Value(val));
      emitter.emit(
          {.mnemonic = MOV, .operand1 = (uint8_t)target_reg, .operand2 = id});
      return Type::NUM;
    } else if (tag == "EBool") {
      bool val = data["contents"];
      uint8_t id = constant_pool.get_id(Value(val));
      emitter.emit(
          {.mnemonic = MOV, .operand1 = (uint8_t)target_reg, .operand2 = id});
      return Type::BOOL;
    } else if (tag == "EBinOp")
      return compile_expr_bin_op(data["contents"], target_reg);
    else if (tag == "EVar")
      return compile_expr_var(data["contents"], target_reg);
    else if (tag == "EBlock")
      return compile_expr_block(data["contents"], target_reg);
    else if (tag == "EIf")
      return compile_expr_if(data["contents"], target_reg);
    else if (tag == "ECall")
      return compile_expr_call(data["contents"], target_reg);

    error_provider.general_error("Unknown expr tag: " + tag);
    return UNKNOWN;
  }

  Type compile_expr_if(json data, size_t target_reg) {
    Type cond_type = compile_expr(data[0], target_reg);
    if (cond_type != Type::BOOL) {
      error_provider.general_error("Condition in 'if' must be of type 'bool'");
    }

    uint8_t r_cond = target_reg;
    Value placeholder(0.0);
    uint8_t id_else_or_end = constant_pool.get_placeholder(placeholder);
    uint8_t id_end = constant_pool.get_placeholder(placeholder);

    if (data[2].is_null()) {
      // --- If without Else ---
      // Jump to End if cond is false
      emitter.emit(
          {.mnemonic = JMPF, .operand1 = r_cond, .operand2 = id_else_or_end});

      // True block
      compile_expr(data[1], target_reg);

      // End
      constant_pool.update(id_else_or_end, Value((double)emitter.get_size()));
      return Type::VOID;
    } else {
      // --- If with Else ---
      // Jump to False block if cond is false
      emitter.emit(
          {.mnemonic = JMPF, .operand1 = r_cond, .operand2 = id_else_or_end});

      // True block
      Type t_true = compile_expr(data[1], target_reg);
      // Unconditional jump to end
      emitter.emit({.mnemonic = JMP, .operand1 = 0, .operand2 = id_end});

      // False block
      constant_pool.update(id_else_or_end, Value((double)emitter.get_size()));
      Type t_false = compile_expr(data[2], target_reg);

      // End
      constant_pool.update(id_end, Value((double)emitter.get_size()));

      if (t_true != t_false) {
        error_provider.type_mismatch(
            t_true, t_false, "if-else branches must return the same type");
      }
      return t_true;
    }
  }

  Type compile_expr_call(json data, size_t target_reg) {
    string fn_name = data[0];
    json args = data[1];

    if (!fn_sigs.contains(fn_name))
      error_provider.undefined_function(fn_name);

    auto &sig = fn_sigs[fn_name];
    if (args.size() != sig.args.size()) {
      error_provider.argument_count_mismatch(fn_name, sig.args.size(),
                                             args.size());
    }

    // 1. Prepare arguments using ARG instruction
    for (size_t i = 0; i < args.size(); i++) {
      // Evaluate argument into a temporary register (target_reg + 1)
      Type arg_type = compile_expr(args[i], target_reg + 1);
      if (arg_type != sig.args[i].second) {
        error_provider.type_mismatch(sig.args[i].second, arg_type,
                                     "call to '" + fn_name + "' at arg " +
                                         to_string(i));
      }

      // Emit ARG: operand1 = register with value, operand2 = local index in
      // target fn
      uint8_t target_idx = sig.arg_indices.at(sig.args[i].first);
      emitter.emit({.mnemonic = ARG,
                    .operand1 = (uint8_t)(target_reg + 1),
                    .operand2 = target_idx});
    }

    // 2. Emit CALL using function ID directly
    emitter.emit({.mnemonic = CALL,
                  .operand1 = sig.id,
                  .operand2 = (uint8_t)target_reg});

    return sig.ret_type;
  }

  Type compile_expr_block(json data, size_t target_reg) {
    json stmts_array = data[0];
    json result_expr = data[1];
    for (size_t i = 0; i < stmts_array.size(); i++) {
      compile_stmt(stmts_array[i], target_reg);
    }
    if (result_expr.is_null())
      return Type::VOID;
    return compile_expr(result_expr, target_reg);
  }

  void compile_stmt(json data, size_t target_reg) {
    string type = data["tag"];
    if (type == "SVarDec")
      compile_stmt_svardec(data["contents"]);
    if (type == "SVarDef")
      compile_stmt_svardef(data["contents"], target_reg);
    if (type == "SVarRedef")
      compile_stmt_svarredef(data["contents"], target_reg);
    if (type == "SCall")
      compile_stmt_call(data["contents"], target_reg);
    if (type == "SExpr")
      compile_expr(data["contents"], target_reg);
  }

  void compile_stmt_call(json data, size_t target_reg) {
    Type ret_type = compile_expr_call(data, target_reg);
    if (ret_type != VOID) {
      error_provider.warning("Ignored return value of type '" +
                             error_provider.type_to_string(ret_type) + "'");
    }
  }

  void compile_stmt_svardef(json data, size_t target_reg) {
    Type expected_type = data[0];
    string name = data[1];

    unknown_type_guard(data[0]);
    void_type_guard(data[0]);

    Type actual_type = compile_expr(data[2], target_reg);

    if (expected_type != actual_type) {
      error_provider.type_mismatch(expected_type, actual_type,
                                   "definition of '" + name + "'");
    }

    if (!local_vars.contains(name)) {
      local_vars[name] = next_local_idx++;
    }

    uint8_t local_idx = local_vars[name];
    emitter.emit({.mnemonic = STORE,
                  .operand1 = local_idx,
                  .operand2 = (uint8_t)target_reg});

    var_types[name] = expected_type;
  }

  void compile_stmt_svardec(json data) {
    Type type = data[0];
    unknown_type_guard(data[0]);
    void_type_guard(data[0]);

    string name = data[1];
    var_types[name] = type;
    if (!local_vars.contains(name)) {
      local_vars[name] = next_local_idx++;
    }
  }

  void compile_stmt_svarredef(json data, size_t target_reg) {
    string name = data[0];

    if (!var_types.contains(name))
      error_provider.undefined_variable(name);

    Type expected_type = var_types[name];
    Type actual_type = compile_expr(data[1], target_reg);

    if (expected_type != actual_type) {
      error_provider.type_mismatch(expected_type, actual_type,
                                   "redefinition of '" + name + "'");
    }

    uint8_t local_idx = local_vars[name];
    emitter.emit({.mnemonic = STORE,
                  .operand1 = local_idx,
                  .operand2 = (uint8_t)target_reg});
  }

  Type compile_expr_var(json data, size_t target_reg) {
    string name = data;

    if (!var_types.contains(name))
      error_provider.undefined_variable(name);

    uint8_t local_idx = local_vars[name];
    emitter.emit({.mnemonic = LOAD,
                  .operand1 = (uint8_t)target_reg,
                  .operand2 = local_idx});

    return var_types[name];
  }

  Type compile_expr_bin_op(json data, size_t target_reg) {
    MNEMONIC mnemonic = data[0].get<MNEMONIC>();
    Type t1 = compile_expr(data[1], target_reg);
    Type t2 = compile_expr(data[2], target_reg + 1);

    if (mnemonic == ADD || mnemonic == SUB || mnemonic == MUL ||
        mnemonic == DIV || mnemonic == POW) {
      if (t1 != Type::NUM || t2 != Type::NUM) {
        error_provider.general_error(
            "Arithmetic operations only supported for 'num' type");
      }
      emitter.emit({.mnemonic = (uint8_t)mnemonic,
                    .operand1 = (uint8_t)target_reg,
                    .operand2 = (uint8_t)(target_reg + 1)});
      return Type::NUM;
    }

    if (mnemonic == LESS || mnemonic == MORE || mnemonic == LEQ ||
        mnemonic == MOQ) {
      if (t1 != Type::NUM || t2 != Type::NUM) {
        error_provider.general_error("Comparison operations (<, >, <=, >=) "
                                     "only supported for 'num' type");
      }
      emitter.emit({.mnemonic = (uint8_t)mnemonic,
                    .operand1 = (uint8_t)target_reg,
                    .operand2 = (uint8_t)(target_reg + 1)});
      return Type::BOOL;
    }

    if (mnemonic == EQ || mnemonic == NEQ) {
      if (t1 != t2) {
        error_provider.type_mismatch(t1, t2, "equality comparison");
      }
      if (t1 != Type::NUM && t1 != Type::BOOL) {
        error_provider.general_error(
            "Equality comparison only supported for 'num' and 'bool' types");
      }
      emitter.emit({.mnemonic = (uint8_t)mnemonic,
                    .operand1 = (uint8_t)target_reg,
                    .operand2 = (uint8_t)(target_reg + 1)});
      return Type::BOOL;
    }

    if (mnemonic == OR || mnemonic == AND) {
      if (t1 != Type::BOOL || t2 != Type::BOOL) {
        error_provider.general_error(
            "Logical operations (||, &&) only supported for 'bool' type");
      }
      emitter.emit({.mnemonic = (uint8_t)mnemonic,
                    .operand1 = (uint8_t)target_reg,
                    .operand2 = (uint8_t)(target_reg + 1)});
      return Type::BOOL;
    }

    error_provider.general_error("Unsupported binary operator");
    return UNKNOWN;
  }

  void unknown_type_guard(json data) {
    if (data.get<Type>() == UNKNOWN) {
      error_provider.unknown_type(data.get<string>());
    }
  }

  void void_type_guard(json data) {
    if (data.get<Type>() == VOID) {
      error_provider.void_variable_type();
    }
  }
};

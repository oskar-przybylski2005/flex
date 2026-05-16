#pragma once

#include "Emitter.hpp"
#include "json.hpp"
#include "vm_instruction.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using json = nlohmann::json;
using namespace std;

class FnDef {
public:
  string name;
  string og_file_name;
  FnDef() : name(""), og_file_name("") {}
  FnDef(string name, string og_file_name)
      : name(name), og_file_name(og_file_name) {}
};

class Compiler {
public:
  Compiler() {}

  void load(ifstream &file, string filename) {
    this->filename = filename;

    json data = json::parse(file);
    for (json element : data) {
      process_hl(element);
    }
  }

  bool loaded_main() { return fn_def_map.find("main") != fn_def_map.end(); }

  void save_to_file() { 
    emitter.print_debug(string_pool, constant_pool); 
    emitter.write(string_pool, constant_pool);
  }

private:
  unordered_map<string, FnDef> fn_def_map;
  unordered_map<string, uint8_t> string_to_id;
  vector<string> string_pool;
  vector<double> constant_pool;

  uint8_t get_constant_id(double val) {
    for (size_t i = 0; i < constant_pool.size(); i++) {
        if (constant_pool[i] == val) return (uint8_t)i;
    }
    uint8_t id = (uint8_t)constant_pool.size();
    constant_pool.push_back(val);
    return id;
  }

  uint8_t get_string_id(string name) {
    if (string_to_id.find(name) == string_to_id.end()) {
      uint8_t id = string_pool.size();
      string_pool.push_back(name);
      string_to_id[name] = id;
    }
    return string_to_id[name];
  }

  string filename;
  Emiter emitter;

  void process_hl(json data) {
    string type = data["tag"];
    if (type == "HLFn")
      compile_fn(data);
  }

  void compile_fn(json data) {
    string name = data["contents"][0];
    json body = data["contents"][1];

    if (fn_def_map.find(name) != fn_def_map.end()) {
      cerr << "Function redefinition is not allowed!" << endl;
    }

    compile_expr(body, 0);
    fn_def_map[name] = FnDef(name, filename);
  }

  void compile_expr(json data, size_t target_reg) {
    string type = data["tag"];
    if (type == "ENum") {
      double val = data["contents"];
      uint8_t id = get_constant_id(val);
      emitter.emit({.mnemonic = MOV, .operand1 = (uint8_t)target_reg, .operand2 = id});
    }
    else if (type == "EBinOp")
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
    if (type == "SVarDec") compile_stmt_svardec(data["contents"]);
    if (type == "SVarDef") compile_stmt_svardef(data["contents"], target_reg);
    if (type == "SVarRedef") compile_stmt_svarredef(data["contents"], target_reg);
  }

  void compile_stmt_svardef(json data, size_t target_reg) {
    // data[0] to typ (ignorujemy go teraz, bo wszystko to 'num')
    string name = data[1];
    compile_expr(data[2], target_reg);
    uint8_t name_id = get_string_id(name);
    emitter.emit({.mnemonic = STORE, .operand1 = (uint8_t)target_reg, .operand2 = name_id});
  }

  void compile_stmt_svardec(json data) {
    // ignorujemy deklaracje bez definicji w tej uproszczonej wersji
  }

  void compile_stmt_svarredef(json data, size_t target_reg) {
    string name = data[0];
    compile_expr(data[1], target_reg);
    uint8_t name_id = get_string_id(name);
    emitter.emit({.mnemonic = STORE, .operand1 = (uint8_t)target_reg, .operand2 = name_id});
  }

  void compile_expr_var(json data, size_t target_reg) {
    string name = data; 
    uint8_t name_id = get_string_id(name);
    emitter.emit({.mnemonic = LOAD, .operand1 = (uint8_t)target_reg, .operand2 = name_id});
  }

  void compile_expr_bin_op(json data, size_t target_reg) {
    MNEMONIC mnemonic = data[0].get<MNEMONIC>();
    compile_expr(data[1], target_reg);
    compile_expr(data[2], target_reg + 1);
    emitter.emit({.mnemonic = (uint8_t)mnemonic, .operand1 = (uint8_t)target_reg, .operand2 = (uint8_t)(target_reg + 1)});
  }
};

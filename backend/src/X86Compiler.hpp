#pragma once

#include "ErrorProvider.hpp"
#include "X86Emitter.hpp"
#include "vm_instruction.hpp"
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>

using json = nlohmann::json;
using namespace std;

class X86Compiler {
public:
  X86Compiler() : error_provider(&filename, &current_fn) {}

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

  void save_to_file(string out_filename) { emitter.save_to_file(out_filename); }

private:
  struct FnSig {
    string name;
    Type ret_type;
  };

  unordered_map<string, FnSig> fn_sigs;
  string filename;
  string current_fn;
  ErrorProvider error_provider;
  X86Emitter emitter;

  void analyze_fn_signature(json data) {
    string name = data[0];
    Type ret_type = data[2];
    fn_sigs[name] = {name, ret_type};
  }

  void compile_fn(json data) {
    string name = data[0];
    current_fn = name;
    json body = data[3];

    emitter.emit_label(name);
    emitter.emit_instr("push rbp");     // save previous frame location
    emitter.emit_instr("mov rbp, rsp"); // set current sp as frame start

    emitter.emit_comment("starting function" + name);
    compile_expr(body);

    emitter.emit_instr("pop rbp"); // retrieve previous function frame
    emitter.emit_instr("ret");     // return to previous function
  }

  void compile_expr(json data) {
    string tag = data["tag"];
    if (tag == "ENum")
      compile_expr_num(data["contents"]);
    else if (tag == "EBinOp")
      compile_expr_bin(data["contents"]);
    else
      error_provider.general_error("X86Compiler: Unsupported expr tag: " + tag);
  }

  void compile_expr_bin(json data) {
    MNEMONIC mnemonic = data[0].get<MNEMONIC>();
    compile_expr(data[1]);
    emitter.emit_instr("push rax");

    compile_expr(data[2]);
    emitter.emit_instr("mov rbx, rax");
    emitter.emit_instr("pop rax");

    if(mnemonic == ADD) emitter.emit_instr("add rax, rbx");
  }

  void compile_expr_num(json data) {
    double val = data["contents"];
    // For now, let's just move it to rax as an integer for the exit code.
    emitter.emit_instr("mov rax, " + to_string((long long)val));
  }
};

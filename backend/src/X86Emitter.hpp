#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <fstream>

using namespace std;

class X86Emitter {
public:
    X86Emitter() {
        // Initialize with basic boilerplate
        asm_lines.push_back("section .text");
        asm_lines.push_back("global main");
        asm_lines.push_back("");
    }

    void emit_label(string name) {
        asm_lines.push_back(name + ":");
    }

    void emit_instr(string instr) {
        asm_lines.push_back("    " + instr);
    }

    void emit_comment(string msg){
        asm_lines.push_back(" ;;  " + msg);
    }

    void save_to_file(string filename) {
        ofstream out(filename);
        for (const auto& line : asm_lines) {
            out << line << "\n";
        }
        out.close();
    }

    void print() {
        for (const auto& line : asm_lines) {
            cout << line << "\n";
        }
    }

private:
    vector<string> asm_lines;
};

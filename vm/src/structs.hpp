#pragma once
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

struct Config {
  int init_value = 0.0;
  bool debugger = false;
};

struct Frame {
    vector<double> vregs;
    unordered_map<string, double> variables;

    Frame() : vregs(256, 0.0) {}
};

struct CallInfo {
    size_t return_pc;
    uint8_t target_reg;
};

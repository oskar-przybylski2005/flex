#pragma once
#include "Value.hpp"
#include <cstdint>

using namespace std;

struct Config {
  double init_value = 0.0;
  bool debugger = false;
};

struct Frame {
    Value vregs[32];
    Value locals[32];

    Frame() {
        // No need to zero-initialize everything if we're careful, 
        // but for safety we can, or just let it be.
    }
};


struct CallInfo {
    size_t return_pc;
    uint8_t target_reg;
};

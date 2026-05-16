#include "VM.hpp"
#include <ostream>

#ifdef DEBUGGER
#include "Debugger.hpp"
#endif

#include <iostream>
#include <string>

using namespace std;

int main(int argc, char** argv) {
    if (argc < 2) {
        cerr << "Usage: " << argv[0] << " <binary.bfx> [--debug] [--init <val>]" << endl;
        return 1;
    }

    bool debug_mode = false;
    double init_val = 0.0;
    for (int i = 1; i < argc; ++i) {
        if (string(argv[i]) == "--debug") {
            debug_mode = true;
        }
        if (string(argv[i]) == "--init" && i + 1 < argc) {
            init_val = stod(argv[i+1]);
        }
    }

    try {
        VM vm;
        vm.load(argv[1]);
        
        if (debug_mode) {
#ifdef DEBUGGER
            Debugger dbg(vm, argv[1]);
            dbg.run();
#else
						cerr << "vm was compiled without debugger support" << endl;
#endif
        } else {
            vm.run(init_val);
        }
    } catch (const std::exception& e) {
        cerr << "VM Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}

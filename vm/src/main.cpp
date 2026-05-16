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
        cerr << "Usage: " << argv[0] << " <binary.bfx> [--debug]" << endl;
        return 1;
    }

    bool debug_mode = false;
    if (argc >= 3 && string(argv[2]) == "--debug") {
        debug_mode = true;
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
            vm.run();
        }
    } catch (const std::exception& e) {
        cerr << "VM Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}

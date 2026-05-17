#include "VM.hpp"
#include "structs.hpp"
#include <cstdlib>
#include <ostream>

#ifdef DEBUGGER
#include "Debugger.hpp"
#endif

#include <iostream>
#include <string>

using namespace std;

Config global_config;

void parse_config(int argc,char** argv) {
  for (int i = 1; i < argc; ++i) {
    string_view arg = argv[i];

    if (arg == "-i" || arg == "--init") {
      if (i + 1 < argc) {
        global_config.init_value = stoi(argv[++i]);
      } else {
        cerr << "no init value were provided for: " << arg << '\n';
				exit(EXIT_FAILURE);
      }
    } else if (arg == "-d" || arg == "--debug") {
      global_config.debugger = true;
    } else if (arg.starts_with("-")) {
      cerr << "Unknown option: " << arg << '\n';
			exit(EXIT_FAILURE);
    }
  }
}

int main(int argc, char **argv) {
  if (argc < 2) {
    cerr << "Usage: " << argv[0] << " <binary.bfx> [--debug] [--init <val>]"
         << endl;
    return 1;
  }

	parse_config(argc, argv);

  try {
    VM vm;
    vm.load(argv[1]);

    if (global_config.debugger) {
#ifdef DEBUGGER
      Debugger dbg(vm, argv[1]);
      dbg.run();
#else
      cerr << "vm was compiled without debugger support" << endl;
#endif
    } else {
      vm.run();
    }
  } catch (const std::exception &e) {
    cerr << "VM Error: " << e.what() << endl;
    return 1;
  }

  return 0;
}

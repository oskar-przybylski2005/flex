#include "Compiler.hpp"
#include "X86Compiler.hpp"
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

using json = nlohmann::json;
using namespace std;

int main(int argc, char **argv) {
  if (argc < 2)
    return 1;

  bool use_x86 = false;
  int start_idx = 1;

  if (string(argv[1]) == "--x86") {
    use_x86 = true;
    start_idx = 2;
  }

  if (start_idx >= argc) {
    cerr << "No input files provided\n";
    return 1;
  }

  try {
    if (use_x86) {
      X86Compiler comp;
      for (int i = start_idx; i < argc; i++) {
        string filename = argv[i];
        ifstream file(filename);
        if (!file.is_open()) {
          cerr << "Cannot open file: " << filename << "\n";
          return 1;
        }
        comp.load(file, filename);
      }
      comp.save_to_file("out.asm");
      cout << "Generated out.asm" << endl;
    } else {
      Compiler comp;
      for (int i = start_idx; i < argc; i++) {
        string filename = argv[i];

        ifstream file(filename);
        if (!file.is_open()) {
          cerr << "Cannot open file: " << filename << "\n";
          return 1;
        }

        comp.load(file, filename);
      }

      if (!comp.loaded_main())
        throw runtime_error("No main definition was loaded!");

      comp.save_to_file();
    }
  } catch (const exception &e) {
    cerr << e.what() << endl;
    return 1;
  }

  return 0;
}

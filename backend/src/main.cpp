#include "Compiler.hpp"
#include <fstream>
#include <iostream>
#include <stdexcept>

using json = nlohmann::json;
using namespace std;

int main(int argc, char **argv) {
  if (argc < 2)
    return 1;

  try {
    Compiler comp;
    for (int i = 1; i < argc; i++) {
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
  } catch (const exception &e) {
    cerr << e.what() << endl;
    return 1;
  }

  return 0;
}

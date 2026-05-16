#include "Compiler.hpp"
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <vector>

using json = nlohmann::json;
using namespace std;



int main(int argc, char **argv) {
  if (argc < 2)
    return 1;

	Compiler comp;
  for (size_t i = 1; i < argc; i++) {
		string filename = argv[i];

    ifstream file(filename);
    if (!file.is_open()) {
      cerr << "Cannot open file: " << filename << "\n";
      return 1;
    }

		comp.load(file,filename);
  }

  if (!comp.loaded_main())
    throw runtime_error("No main definition was loaded!");


	comp.save_to_file();

  return 0;
}

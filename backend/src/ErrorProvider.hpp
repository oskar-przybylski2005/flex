#pragma once

#include "vm_instruction.hpp"
#include <iostream>
#include <string>

using namespace std;

class ErrorProvider {
public:
  ErrorProvider(const string *filename, const string *current_function)
      : filename(filename), current_function(current_function) {}

  void type_mismatch(Type expected, Type actual, const string &context = "") {
    string msg = "\033[1;31mError:\033[0m Type mismatch";
    if (!context.empty()) {
      msg += " in " + context;
    }
    msg += ".\n";
    msg += "  Expected: \033[1;32m" + type_to_string(expected) + "\033[0m\n";
    msg += "  Got:      \033[1;31m" + type_to_string(actual) + "\033[0m\n";
    msg += "  In function: '" + *current_function + "'\n";
    msg += "  File: " + *filename;

    throw runtime_error(msg);
  }

  void void_variable_type(){
    string msg = "\033[1;31mError:\033[0m Variable cannot be of type: '\033[1;31mvoid\033[0m'.\n";
    msg += "  In function: '" + *current_function + "'\n";
    msg += "  File: " + *filename;

    throw runtime_error(msg);
  }

  void unknown_type(const string &type_name) {
    string msg = "\033[1;31mError:\033[0m Unknown type '\033[1;31m" + type_name +
                 "\033[0m'.\n";
    msg += "  In function: '" + *current_function + "'\n";
    msg += "  File: " + *filename;

    throw runtime_error(msg);
  }

  void undefined_variable(const string &var_name) {
    string msg = "\033[1;31mError:\033[0m Using undefined variable '\033[1;31m" +
                 var_name + "\033[0m'.\n";
    msg += "  In function: '" + *current_function + "'\n";
    msg += "  File: " + *filename;

    throw runtime_error(msg);
  }

  void undefined_function(const string &fn_name) {
    string msg = "\033[1;31mError:\033[0m Calling undefined function '\033[1;31m" +
                 fn_name + "\033[0m'.\n";
    msg += "  File: " + *filename;

    throw runtime_error(msg);
  }

  void argument_count_mismatch(const string &fn_name, size_t expected,
                               size_t actual) {
    string msg = "\033[1;31mError:\033[0m Argument count mismatch for '\033[1;34m" +
                 fn_name + "\033[0m'.\n";
    msg += "  Expected: " + to_string(expected) + "\n";
    msg += "  Got:      " + to_string(actual) + "\n";
    msg += "  In function: '" + *current_function + "'\n";
    msg += "  File: " + *filename;

    throw runtime_error(msg);
  }

  void general_error(const string &message) {
    string msg = "\033[1;31mError:\033[0m " + message + "\n";
    if (!current_function->empty()) {
      msg += "  In function: '" + *current_function + "'\n";
    }
    msg += "  File: " + *filename;

    throw runtime_error(msg);
  }

  void warning(const string &message) {
    cerr << "\033[1;33mWarning:\033[0m " << message << "\n";
    if (!current_function->empty()) {
      cerr << "  In function: '" << *current_function << "'\n";
    }
    cerr << "  File: " << *filename << endl;
  }

  string type_to_string(Type t) {
    switch (t) {
    case NUM:
      return "num";
    case BOOL:
      return "bool";
    case VOID:
      return "void";
    case UNKNOWN:
      return "unknown";
    default:
      return "???";
    }
  }

private:
  const string *filename;
  const string *current_function;
};

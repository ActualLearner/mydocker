#pragma once
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct options {
  bool log = false;
  int cpu = 50;
  int memory = 268435456;

  void setMemoryMB(int val) { memory = val * 1048576; }
};

class Parser {
public:
  options opts;
  vector<string> args;
  bool valid = true;

  Parser(char **input);

  vector<string> parse(char **arr);

  static vector<string> get_cpp_arr(char **arr);
  static vector<char *> get_c_arr(vector<string> arr);
};

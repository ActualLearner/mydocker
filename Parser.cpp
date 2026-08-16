#include "Parser.h"
#include <string>
#include <vector>

using namespace std;

static bool parse_int(const string &s, int &out) {
  try {
    size_t pos = 0;
    out = stoi(s, &pos);
    return pos == s.size();
  } catch (...) {
    return false;
  }
}

Parser::Parser(char **input) {
  vector<string> arr = Parser::get_cpp_arr(input);
  vector<string> result;

  for (int i = 0; i < arr.size(); i++) {
    if (arr[i] == "-d") {
      this->opts.log = true;
    } else if (arr[i] == "--cpu") {
      int val;
      if (i + 1 >= arr.size() || !parse_int(arr[i + 1], val) || val > 100 ||
          val < 0) {
        cerr << "Please specify valid cpu percentage" << endl;
        this->valid = false;
        return;
      }
      this->opts.cpu = val;
    } else if (arr[i] == "--memory") {
      int val;
      if (i + 1 >= arr.size() || !parse_int(arr[i + 1], val) || val < 0) {
        cerr << "Please specify valid memory in megabytes." << endl;
        this->valid = false;
        return;
      }
      this->opts.setMemoryMB(val);
    } else {
      result.push_back(arr[i]);
    }
  }

  args = result;
};

vector<string> Parser::get_cpp_arr(char **arr) {
  vector<string> result;

  while (*arr != nullptr) {
    result.push_back(string(*arr));
    arr++;
  }
  return result;
}

vector<char *> Parser::get_c_arr(vector<string> arr) {
  vector<char *> result;

  for (string word : arr) {
    result.push_back((char *)word.c_str());
  }

  result.push_back(nullptr);
  return result;
}

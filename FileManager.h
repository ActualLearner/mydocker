#pragma once
#include <string>
using namespace std;

class FileManager {
public:
  static void createFile(string fileName);
  static void append(string fileName, string content);
};

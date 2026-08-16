#pragma once
#include <string>
using namespace std;

class FileManager {
public:
  static void createFile(string fileName);
  static bool append(string fileName, string content);
  static void open(string fileName);
  static void copy(string src, string dest);
  static void delete_file(string fileName);
  static void remove_line(string fileName, string token);
};

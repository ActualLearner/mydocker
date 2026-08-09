#include "FileManager.h"
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

void FileManager::createFile(string fileName) {

  ifstream file_stream(fileName);
  if (file_stream.good()) {
    file_stream.close();
    return;
  }

  ofstream wstream(fileName);

  if (wstream.is_open()) {
    wstream.close();
  } else {
    cerr << "Error while creating file";
  }
}

void FileManager::append(string fileName, string content) {

  ofstream file_stream(fileName, ios_base::app);
  if (file_stream.is_open()) {
    file_stream << content;
    file_stream.close();
  } else {
    cerr << "Error while writing to file";
  }
}

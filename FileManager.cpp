#include "FileManager.h"
#include <cerrno>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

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

bool FileManager::append(string fileName, string content) {

  ofstream file_stream(fileName, ios_base::app);
  if (file_stream.is_open()) {
    file_stream << content;
    file_stream.close();
    return true;
  }
  cerr << "Error while writing to file: " << fileName << endl;
  return false;
}

void FileManager::open(string fileName) {
  ifstream file_stream(fileName);

  if (file_stream.is_open()) {
    cout << file_stream.rdbuf();
    file_stream.close();
  } else {
    cerr << "Error while reading file: " << fileName << endl;
  }
}

void FileManager::copy(string src, string dest) {
  ifstream read_from(src);
  ofstream write_into(dest);

  if (read_from.is_open() and write_into.is_open()) {
    write_into << read_from.rdbuf();
    read_from.close();
    write_into.close();
  } else {
    cerr << "Error copying";
  }
}

void FileManager::delete_file(string fileName) {
  if (remove(fileName.c_str()) != 0 && errno != ENOENT) {
    perror("Deleting temp file failed");
  }
}

void FileManager::remove_line(string fileName, string token) {
  ifstream in(fileName);
  if (!in.is_open()) {
    return;
  }

  vector<string> keep;
  string line;
  while (getline(in, line)) {
    stringstream ss(line);
    string first;
    ss >> first;
    if (first != token) {
      keep.push_back(line);
    }
  }
  in.close();

  ofstream out(fileName, ios_base::trunc);
  if (!out.is_open()) {
    return;
  }
  for (const string &l : keep) {
    out << l << "\n";
  }
  out.close();
}

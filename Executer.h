#pragma once
#include "FileManager.h"
#include <err.h>
#include <fstream>
#include <iostream>
#include <sched.h>
#include <sstream>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <sys/mman.h>
#include <sys/utsname.h>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>
#define STACK_SIZE (1024 * 1024)

using namespace std;

class Executer {
  string arg;

  static int run_program(void *arg);
  static string find_program(string arg);

public:
  Executer(string a);
  void execute();
};

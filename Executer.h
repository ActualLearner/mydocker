#pragma once
#include "FileManager.h"
#include "Parser.h"
#include <err.h>
#include <fcntl.h>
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

struct RunArgs {
  options opts;
  const char *rootfs;
  int fd = -1;
  int sync_to_parent[2] = {-1, -1};
  int sync_to_child[2] = {-1, -1};
  vector<string> program_args;
};

class Executer {
public:
  static void execute(vector<string> prog_args, options opts);
  static int run_program(void *arg);
  static string find_program(string arg);
};

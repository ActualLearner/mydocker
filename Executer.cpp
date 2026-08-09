#include "Executer.h"

using namespace std;

Executer::Executer(string a) : arg(a) {};

void Executer::execute() {

  char *stack;
  char *stackTop;
  pid_t pid;

  stack = (char *)mmap(NULL, STACK_SIZE, PROT_READ | PROT_WRITE,
                       MAP_PRIVATE | MAP_ANONYMOUS | MAP_STACK, -1, 0);

  if (stack == MAP_FAILED)
    err(EXIT_FAILURE, "mmap");

  stackTop = stack + STACK_SIZE;
  pid =
      clone(run_program, stackTop, CLONE_NEWPID | CLONE_NEWNS | CLONE_NEWCGROUP,
            (void *)arg.c_str());

  if (pid == -1) {
    err(EXIT_FAILURE, "clone");
  }

  FileManager::createFile("pids.txt");
  FileManager::append("pids.txt", to_string(pid) + "\n");
}

int Executer::run_program(void *arg) {
  if (!arg)
    cerr << "Provide a string";

  const string path = find_program((const char *)arg);
  char **args = nullptr;

  return execv(path.c_str(), args);
}

string Executer::find_program(string arg) {

  const string path = getenv("PATH");
  const char delimiter = ':';

  vector<string> dirs;
  string curr;
  stringstream ss(path);

  while (getline(ss, curr, delimiter)) {
    dirs.push_back(curr);
  }

  for (const string dir : dirs) {
    string path = dir + '/' + arg;
    ifstream file_stream(path);

    if (file_stream.good()) {
      file_stream.close();
      return path;
    }
  }

  throw runtime_error("file couldn't be found");
}

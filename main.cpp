#include "Executer.h"
#include "FileManager.h"
#include "Parser.h"
#include <csignal>
#include <unistd.h>

using namespace std;

int main(int argc, char **argv) {

  if (argc < 2) {
    cout << "Please specify an option or use help." << endl;
    return 1;
  }

  Parser parser = Parser(argv);

  if (!parser.valid) {
    return 1;
  }

  if (parser.args[1] == "help" || parser.args[1] == "--help") {
    cout << "Usage: ./main <command> [options]" << endl
         << endl
         << "Commands:" << endl
         << "  run <program> [args...] [--cpu N] [--memory N] [-d]" << endl
         << "                 Run a program inside a container." << endl
         << "                 --cpu N      limit CPU usage to N% (0-100)" << endl
         << "                 --memory N   limit memory usage to N MB" << endl
         << "                 -d           save output to <pid>.txt" << endl
         << "  list                       List containers" << endl
         << "  logs <pid>                 Show saved output of a -d run" << endl
         << "  delete <pid>               Delete a container and its files" << endl
         << "  clear                      Remove all container records" << endl;
  } else if (parser.args[1] == "list") {
    FileManager::open("pids.txt");
  } else if (parser.args[1] == "run") {
    if (parser.args.size() < 3) {
      cerr << "Please specify a program to run." << endl;
      return 1;
    }
    vector<string> prog_args(parser.args.begin() + 2, parser.args.end());
    Executer::execute(prog_args, parser.opts);
  } else if (parser.args[1] == "logs") {
    if (parser.args.size() < 3) {
      cerr << "Specify pid of container to view logs. See ./main list for "
              "pid's."
           << endl;
      return 1;
    }
    FileManager::open(parser.args[2] + ".txt");
  } else if (parser.args[1] == "clear") {
    FileManager::delete_file("pids.txt");
    FileManager::createFile("pids.txt");
  } else if (parser.args[1] == "delete") {
    if (parser.args.size() < 3) {
      cerr << "Specify pid of container to delete. See ./main list for pid's."
           << endl;
      return 1;
    }
    string pid = parser.args[2];
    if (pid.find_first_not_of("0123456789") != string::npos) {
      cerr << "Invalid pid: " << pid << endl;
      return 1;
    }
    if (kill(stoi(pid), SIGKILL) == 0) {
      cout << "Killed container " << pid << endl;
    }
    FileManager::remove_line("pids.txt", pid);
    FileManager::delete_file(pid + ".txt");
    if (rmdir(("/sys/fs/cgroup/mydocker/" + pid).c_str()) == 0) {
      cout << "Removed cgroup for " << pid << endl;
    }
    cout << "Deleted container " << pid << endl;
  } else {
    cerr << "Invalid command. Use ./main help for usage." << endl;
  }

  return 0;
}

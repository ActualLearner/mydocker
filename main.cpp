#include "Executer.h"

using namespace std;

int main(int argc, char *argv[]) {

  if (argc < 2) {
    cout << "Please specify an option or use help." << endl;
    return 1;
  }

  string cmd = argv[1];

  if (cmd == "list") {
    cout << "listing..." << endl;
  } else if (cmd == "run") {

    if (argc < 3) {
      cout << "Please specify a program to run." << endl;
      return 1;
    }

    Executer ex = Executer(argv[2]);
    ex.execute();

  } else {
    cout << "unknown command" << endl;
  }
  return 0;
}

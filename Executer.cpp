#include "Executer.h"
#include "FileManager.h"
#include "Parser.h"
#include <fcntl.h>
#include <sched.h>
#include <sys/stat.h>
#include <unistd.h>

using namespace std;

void Executer::execute(vector<string> prog_args, options opts) {
  const string program = prog_args[0];

  char *stack;
  char *stackTop;
  pid_t pid;

  stack = (char *)mmap(NULL, STACK_SIZE, PROT_READ | PROT_WRITE,
                       MAP_PRIVATE | MAP_ANONYMOUS | MAP_STACK, -1, 0);

  if (stack == MAP_FAILED)
    err(EXIT_FAILURE, "mmap");

  stackTop = stack + STACK_SIZE;

  char cwd[4096];
  if (getcwd(cwd, sizeof(cwd)) == nullptr)
    err(EXIT_FAILURE, "getcwd");
  string rootfs = string(cwd) + "/rootfs";

  // pipes used to synchronize cgroup setup with the child:
  // sync_to_parent: child -> parent (alive signal)
  // sync_to_child:  parent -> child (go signal)
  int sync_to_parent[2];
  int sync_to_child[2];
  if (pipe(sync_to_parent) == -1 || pipe(sync_to_child) == -1)
    err(EXIT_FAILURE, "pipe");

  RunArgs args;
  args.opts = opts;
  args.rootfs = rootfs.c_str();
  args.program_args = prog_args;
  args.sync_to_parent[0] = sync_to_parent[0];
  args.sync_to_parent[1] = sync_to_parent[1];
  args.sync_to_child[0] = sync_to_child[0];
  args.sync_to_child[1] = sync_to_child[1];

  if (opts.log) {
    int fd = open("mydocker_log.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    args.fd = fd;
  }

  pid = clone(run_program, stackTop,
              CLONE_NEWPID | CLONE_NEWNS | CLONE_NEWCGROUP | SIGCHLD,
              (void *)&args);

  if (pid == -1) {
    err(EXIT_FAILURE, "clone");
  }

  // wait for the child to signal it's alive, then apply cgroup limits
  // before letting it run the program
  close(sync_to_parent[1]);
  close(sync_to_child[0]);
  char c;
  if (read(sync_to_parent[0], &c, 1) == 1) {
    string cgroupPath = "/sys/fs/cgroup/mydocker/" + to_string(pid);
    mkdir("/sys/fs/cgroup/mydocker", 0755);
    bool ok = true;
    ok &= FileManager::append("/sys/fs/cgroup/mydocker/cgroup.subtree_control",
                              "+memory +cpu");
    mkdir(cgroupPath.c_str(), 0755);
    ok &= FileManager::append(cgroupPath + "/memory.max",
                              to_string(opts.memory));
    ok &= FileManager::append(cgroupPath + "/cpu.max",
                              to_string(opts.cpu * 1000) + " 100000");
    ok &= FileManager::append(cgroupPath + "/cgroup.procs", to_string(pid));
    if (!ok) {
      cerr << "Warning: cgroup limits could not be applied; container will "
              "run without them."
           << endl;
    }
    // tell the child to go
    write(sync_to_child[1], "g", 1);
  }
  close(sync_to_parent[0]);
  close(sync_to_child[1]);

  FileManager::createFile("pids.txt");
  FileManager::append("pids.txt", to_string(pid) + " " + program + "\n");

  waitpid(pid, NULL, 0);

  // cleanup
  rmdir(("/sys/fs/cgroup/mydocker/" + to_string(pid)).c_str());
  munmap(stack, STACK_SIZE);

  if (opts.log) {
    close(args.fd);
    string fileName = to_string(pid) + ".txt";
    if (rename("mydocker_log.txt", fileName.c_str()) != 0) {
      perror("rename");
    };
  }
}

int Executer::run_program(void *args) {
  RunArgs *ptr = (RunArgs *)args;
  const string program = ptr->program_args[0];

  // handshake with the parent: signal we're alive, then wait for it to
  // apply cgroup limits before running the program
  if (ptr->sync_to_parent[1] >= 0) {
    close(ptr->sync_to_parent[0]);
    close(ptr->sync_to_child[1]);
    char c = 'x';
    if (write(ptr->sync_to_parent[1], &c, 1) == 1) {
      read(ptr->sync_to_child[0], &c, 1);
    }
    close(ptr->sync_to_parent[1]);
    close(ptr->sync_to_child[0]);
  }

  if (chroot(ptr->rootfs) != 0) {
    perror("chroot");
    return -1;
  }
  if (chdir("/") != 0) {
    perror("chdir");
    return -1;
  }

  // resolve the program inside the container's filesystem
  const string path = find_program(program);
  if (path.empty()) {
    cerr << "Program '" << program << "' not found in container filesystem"
         << endl;
    return -1;
  }

  vector<char *> argv;
  argv.push_back((char *)path.c_str());
  for (size_t i = 1; i < ptr->program_args.size(); i++) {
    argv.push_back((char *)ptr->program_args[i].c_str());
  }
  argv.push_back(nullptr);

  if (ptr->opts.log) {
    if (ptr->fd == -1) {
      cerr << "Failed to open file." << endl;
      return -1;
    }
    if (dup2(ptr->fd, STDOUT_FILENO) == -1 ||
        dup2(ptr->fd, STDERR_FILENO) == -1) {
      cerr << "Failed to redirect output stream" << endl;
      return -1;
    }
    close(ptr->fd);
  }

  execv(path.c_str(), argv.data());
  perror("execv error:");
  return -1;
}

string Executer::find_program(string arg) {

  const char *path_env = getenv("PATH");
  const string path = (path_env != nullptr && *path_env != '\0')
                          ? path_env
                          : "/bin:/usr/bin:/sbin:/usr/sbin";
  const char delimiter = ':';

  string curr;
  stringstream ss(path);

  while (getline(ss, curr, delimiter)) {
    string candidate = curr + '/' + arg;
    ifstream file_stream(candidate);

    if (file_stream.good()) {
      file_stream.close();
      return candidate;
    }
  }

  return "";
}

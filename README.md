# MyDocker

A small Linux container runtime written in C++. It runs a program in its own namespaces and root filesystem, with optional CPU and memory limits, using the same kernel features Docker is built on.

## Commands

| Command | What it does |
|---|---|
| `run <program> [args...]` | Run a program inside a container |
| `run ... --cpu N` | Limit CPU usage to N% (0-100) |
| `run ... --memory N` | Limit memory to N MB |
| `run ... -d` | Save the output to `<pid>.txt` |
| `list` | List containers |
| `logs <pid>` | Show the saved output of a `-d` run |
| `delete <pid>` | Kill a container and remove its files and cgroup |
| `clear` | Remove all container records |

## Build and run

Requires Linux with cgroup v2, `g++`, and root access (for `clone` namespaces, `chroot`, and cgroups).

```sh
g++ -std=c++17 *.cpp -o main

# The container's root filesystem goes in ./rootfs, for example Alpine's minirootfs:
mkdir rootfs && tar -xzf alpine-minirootfs-*.tar.gz -C rootfs

sudo ./main run ls /
sudo ./main run sh -c "echo hello" --memory 64 --cpu 50 -d
```

## How it works

- **`clone`** starts the child process in new PID, mount, and cgroup namespaces, so it gets its own view of process IDs, mounts, and cgroups.
- **cgroup v2** applies the limits. The parent writes `memory.max` and `cpu.max`, then adds the child to the group.
- **Pipes** keep the two in step. The child waits until the parent has applied the limits, so the program never runs without them being attempted first.
- **`chroot`** makes `./rootfs` the container's root directory before the program is found and started with `execv`.

## Limits

There is no network namespace, image format, or layered filesystem, and `/proc` is not mounted inside the container.

# MyDocker

## Introduction

Started off with myshell, now we're making docker from scratch(no ai obv). MyDocker is container runtime that allows you to run executables inside their own "container". The project is made in C++ and uses underlying linux kernel features to implement docker features.

## What it does

A quick rundown of provided features:

1. List containers:
   Allows listing and viewing the containers process id's, status, names, etc. Use `./main list` for this.

2. Run executables:
   Specify the name of an executable to run. Use `./main run {executable}`

## Concepts Used

- System Calls
  Primary way of request kernel features. We typically use C functions to perform system calls.

- **Clone System Call**
  Clone function in C performs a system call just like fork with the following exceptions:
  - It immediately invokes the function passed to it inside the child process.
  - Returns -1 on failure, and returns the pid to the parent on success. Nothing is returned to the child since the argument function is invoked in it immediately.

  There's prolly more to it than this, use `man clone` in your cli for more information.

- **Namespaces**:

- **cgroups**

- **chroot**

# Minimal Shell for (x86-64) Linux Systems

This repository contains a minimal shell program written for x86-64 Linux systems. The objective of this project is to demonstrate how to implement a basic Unix shell using only direct system calls, without linking against the standard C library (`libc`). All necessary system call wrappers are provided by hand, using both C (`shell.c`) and x86-64 assembly (`sys.s`).

## Educational Purpose

The project is created for educational purposes to show how Unix system calls can be invoked directly, how a shell can be built without any library dependencies, and how executable size can be minimized. This approach helps learners and developers understand the fundamentals of process control and I/O in Unix-like operating systems at a low level. It may also be useful in environments where binary size or external dependencies must be minimized.

## Provided System Call Wrappers

All system call wrappers such as `sys_read`, `sys_write`, `sys_fork`, `sys_execve`, and `sys_waitid` are defined manually in the source code:
- `shell.c`: Contains the shell logic and syscall wrapper declarations.
- `sys.s`: Implements syscall wrappers in x86-64 assembly.

There is no use of any high-level C library functions; instead, the program interfaces directly with the Linux kernel.

## How to Build and Run

To build and run the shell, use the following commands:

```bash
make all
./shell
```

This will compile the assembly and C files, link them together, and produce a minimal shell executable named `shell`.

## License

This project is licensed under the [MIT](./LICENSE) License.
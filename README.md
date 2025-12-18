# Linux IPC Mechanisms

This project presents a collection of C programs that demonstrate
Linux Inter-Process Communication (IPC) mechanisms using POSIX and
System V APIs. The implementations focus on correct usage of system
calls, clear execution flow, and practical IPC patterns commonly
used in Linux-based systems.

---

## IPC Mechanisms Included

- **Signals** – Asynchronous process event notification  
- **Pipe** – Unidirectional communication between related processes  
- **FIFO (Named Pipe)** – File-based communication between unrelated processes  
- **Message Queue** – Kernel-managed message exchange  
- **Shared Memory** – High-performance memory sharing between processes  
- **Semaphore** – Synchronization and access control  
- **Mutex** – Mutual exclusion in multi-threaded execution  
- **Socket (UNIX Domain)** – Local client-server communication  

---

## Combined IPC Flow

The project also includes a consolidated IPC flow implementation
that demonstrates how multiple IPC mechanisms coexist and interact
within a Linux environment.

The combined implementation covers:
- Signal handling
- Process communication
- Shared memory usage
- Synchronization primitives
- Coordinated execution across threads and processes

This consolidated flow provides a unified reference for IPC behavior
and system call interaction.

---

## Implementation Overview

Each IPC implementation is designed to:
- Use standard Linux and POSIX APIs
- Follow predictable execution paths
- Clearly separate communication and synchronization logic
- Avoid unnecessary abstractions

Programs emphasize correctness and clarity while demonstrating
core IPC concepts used in Linux systems.

---

## Build & Execution

All programs can be compiled using the GNU Compiler Collection (GCC).

```bash
gcc program.c -o program


# Operating Systems Practicals

This repository contains C implementations of standard Operating Systems synchronization and Inter-Process Communication (IPC) concepts. These practicals were developed for my OS coursework.

## Contents

* **Practical 1: Mutex Lock Demonstration (`practical1.c`)**
  Demonstrates race conditions by comparing concurrent thread execution with and without `pthread_mutex_t`. Shows how mutual exclusion prevents lost updates.
* **Practical 2: Producer-Consumer Simulation (`practical2.c`)**
  Solves the classic Producer-Consumer problem using POSIX semaphores (`sem_t`) and a circular buffer to ensure safe, deadlock-free data handoffs.
* **Practical 3: Counting Semaphores (`practical3.c`)**
  Implements a counting semaphore to act as a resource pool, allowing a strict limit of concurrent threads (e.g., 3) into a critical section while queuing the rest.
* **Practical 4: Shared Memory & IPC (`practical4.c`)**
  Demonstrates Inter-Process Communication using System V shared memory (`shmget`, `shmat`). Uses a named POSIX semaphore (`sem_open`) to synchronize reading and writing between a parent and forked child process.

## How to Run (Linux / macOS via OnlineGDB)
These files utilize POSIX standards (`<pthread.h>`, `<semaphore.h>`, `<sys/shm.h>`). 
Compile using GCC with the `-pthread` flag:
`gcc filename.c -o output -pthread`
`./output`
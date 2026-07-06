# 🛠️ Mini-Libc: Freestanding C Standard Library for Linux x86_64

---

## 📌 Project Overview
**Mini-Libc** is a minimalistic, freestanding C Standard Library (`libc`) implementation for Linux x86_64 systems, developed from scratch to act as a functional drop-in replacement for system libraries like `glibc`.

Standard C applications rely heavily on the system library for hardware abstraction, memory management, and process execution. This project removes that dependency entirely: it compiles without standard library linkage (`-nostdlib`) and interacts directly with the **Linux Kernel** using the low-level x86_64 system call interface (`syscall`). Any functionality typically taken for granted in C (from basic string manipulation to dynamic heap allocation and POSIX I/O) has been manually engineered.

---

## ⚙️ Key Architecture & Features

### 1. Direct System Call Interface & `errno` Handling
All OS-level operations are funneled through a custom `syscall()` architecture-specific interface targeting Linux x86_64 registers (`RAX`, `RDI`, `RSI`, etc.).
* **Error Management (`<errno.h>`):** Properly implemented the global `errno` variable. Every low-level system call wrapper inspects kernel return codes; if a kernel fault occurs (negative return value), the wrapper intercepts the error, sets `errno` to the appropriate error code, and returns `-1` to maintain strict POSIX compliance.

---

### 2. Advanced Memory Allocation Engine (`<stdlib.h>`, `<sys/mman.h>`)
Implemented a complete dynamic memory allocator without using standard heap infrastructure:
* **Kernel Memory Mapping:** Utilizes direct `mmap()`, `mremap()`, and `munmap()` system calls to request and release anonymous virtual memory pages directly from the operating system.
* **Heap Management (`mem_list`):** Engineered a custom internal linked-list structure (`mem_list`) to track allocated memory blocks, block sizes, and addresses. This allows standard API functions like `malloc()`, `calloc()`, `realloc()`, and `realloc_array()` to manage memory safely, resize buffers dynamically, and perform clean deallocations via `free()`.

---

### 3. Low-Level POSIX File I/O (`<unistd.h>`, `<sys/fcntl.h>`, `<sys/stat.h>`)
Implemented essential file system and process I/O primitives:
* **File Operations:** `open()`, `close()`, `lseek()`, `truncate()`, and `ftruncate()`, allowing reading, writing, and resizing of files directly via kernel file descriptors.
* **File Metadata:** Implemented `stat()` and `fstat()` to query and populate inode metadata structures from the file system.
* **Formatted I/O (`<stdio.h>`):** Implemented `puts()` for standard console text output.

---

### 4. Process Control & Timing (`<time.h>`, `<unistd.h>`)
* Implemented process execution suspension using the kernel's high-resolution timing system calls via `nanosleep()` and `sleep()`.
* Added all required declarations and custom header structures (such as `<time.h>`) to support time-based system structures.

---

### 5. String & Memory Manipulation (`<string.h>`)
Re-engineered the complete suite of standard string and raw memory operations, optimizing for execution speed and pointer safety:
* **Memory Operations:** `memset()`, `memcpy()`, `memmove()`, `memcmp()`
* **String Manipulation:** `strcpy()`, `strncpy()`, `strcat()`, `strncat()`, `strlen()`
* **Searching & Comparison:** `strcmp()`, `strncmp()`, `strstr()`, `strrstr()`

---

## 🔬 Under the Hood: Freestanding Execution
Because this library replaces `glibc`, it cannot rely on default compiler initialization routines (like `crt1.o`). 
1. **Custom Entry Point:** The library provides the fundamental entry infrastructure that sets up the stack frame from the Linux kernel.
2. **Environment & Arguments:** Safely extracts command-line arguments (`argc`, `argv`) and passes control to the user's `main()` function.
3. **Safe Termination:** Ensures that when `main()` returns, the program exits cleanly via the `sys_exit` system call instead of causing a CPU segmentation fault.


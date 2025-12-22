# Mini-libc

## Overview

A **minimalistic** [**standard C library**](https://en.wikipedia.org/wiki/C_standard_library) implementation for Linux systems that can be used as a replacement for the **system libc** ([glibc](https://www.gnu.org/software/libc/)). 

The goal is to have a minimally functional libc with features such as string management, basic memory support, and POSIX file I/O.

The implementation is **freestanding** — it does not use any outside library calls. Everything is built on top of the system call interface provided by Linux on an `x86_64` architecture.

## Objectives

- Learn about the structure and functionalities provided by the standard C library
- Work with the syscall interface in Linux
- Gain a better understanding of strings and memory management functions
- Learn how the standard C library provides support for low-level input/output operations

## Project Structure

The project consists of two main directories:

- **`src/`** - The mini-libc implementation
- **`samples/`** - Use cases and tests of mini-libc

### System Call Interface

System call invocation is done via the `syscall()` function defined in `src/syscall.c`, which makes a call to the architecture-specific implementation in `src/internal/arch/x86_64/syscall_arch.h` (hence the dependency on the `x86_64` architecture).

## Implemented Features

### String Operations (`string.h`)

String-handling functions:
- `strcpy()`, `strncpy()` - Copy strings
- `strcat()`, `strncat()` - Concatenate strings
- `strlen()` - Get string length
- `strcmp()`, `strncmp()` - Compare strings
- `strstr()`, `strrstr()` - Find substrings
- `memcpy()`, `memmove()` - Copy memory regions
- `memset()` - Fill memory with a constant byte
- `memcmp()` - Compare memory regions

### Input/Output (`stdio.h`)

Printing and I/O functions:
- `puts()` - Write a string to stdout

### File Operations (`unistd.h`, `sys/fcntl.h`, `sys/stat.h`)

I/O primitives:
- `open()`, `close()` - Open and close files
- `lseek()` - Reposition file offset
- `stat()`, `fstat()` - Get file status
- `truncate()`, `ftruncate()` - Truncate files to a specified length

### Time and Process (`time.h`)

Time-related functions:
- `nanosleep()` - Sleep with nanosecond precision
- `sleep()` - Sleep for a specified number of seconds

### Memory Management (`stdlib.h`, `sys/mman.h`)

Memory allocation functions:
- `malloc()`, `free()` - Allocate and free dynamic memory
- `calloc()` - Allocate and zero-initialize memory
- `realloc()`, `realloc_array()` - Resize allocated memory
- `mmap()`, `mremap()`, `munmap()` - Memory mapping operations

For managing memory areas, a basic list structure is provided in `include/internal/mm/mem_list.h` and `mm/mem_list.c`.

### Error Handling (`errno.h`)

- `errno` - Global error variable set by system calls and library functions to indicate errors
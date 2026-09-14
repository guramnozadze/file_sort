# File Sort

A compact C11 command-line utility that reads text from standard input or a file, sorts the lines, and writes the result to `sorted.txt`.

## What This Demonstrates

- C standard I/O with `FILE *`, `fgets`, `fputs`, and explicit error handling
- Pointer-based data organization using an in-memory line buffer
- A hand-written quicksort implementation that swaps pointers instead of copying full lines
- String processing with `strlen`, `strcpy`, and `strcmp`
- Modular procedural design with focused functions for reading, sorting, comparing, and writing files
- CMake project configuration targeting the C11 standard

The project reflects practical systems-programming fundamentals: working close to memory, managing file streams, and implementing core algorithms directly in C.
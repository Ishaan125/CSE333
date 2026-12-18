# CSE 333 Course Repository

This repository contains C and C++ projects that build on one another to implement low-level data structures, an in-memory and on-disk search index, and a multithreaded HTTP server.

## Repository layout

- [`ex1`](ex1/) - Estimates pi using a series expansion and validates a non-negative integer command-line argument.
- [`ex2`](ex2/) - Demonstrates byte-level memory inspection and copies/sorts a byte array with insertion sort.
- [`ex3`](ex3/) - Implements and exercises a C `Point3d` structure, including allocation, scaling, origin lookup, and NULL handling.
- [`ex4`](ex4/) - Scans a directory for `.txt` files and uses a read-only file module to copy their contents to standard output.
- [`ex5`](ex5/) - Prompts for a positive integer and prints all of its factors.
- [`ex6`](ex6/) - Implements a C++ `Vector` class and tests arithmetic operators, assignment, copy construction, and pass-by-value/reference behavior.
- [`ex7`](ex7/) - Extends the `Vector` implementation with additional operator behavior and tests dot products, scalar multiplication, stream output, and vector addition.
- [`ex8`](ex8/) - Reads whitespace-separated words from a file and uses a C++ `std::map` to count and print each word's frequency.
- [`ex9`](ex9/) - Implements a doubly linked integer list with front/back insertion and removal using smart pointers.
- [`ex10`](ex10/) - Implements a TCP client that resolves a hostname, connects to a remote process, and sends a local file.
- [`ex11`](ex11/) - Implements a TCP server that listens on a port, accepts one client, and writes received data to standard output.
- [`ex12`](ex12/) - Adds pthread-based synchronization to a producer/consumer queue and runs concurrent fish-producing and fish-consuming threads.
- `hw1` - linked list and hash table implementations.
- `hw2` - file crawling, document tables, and an in-memory inverted index.
- `hw3` - disk-based search index serialization, index readers, and an interactive file-search shell.
- `hw4` - socket handling, thread pool management, HTTP parsing, file serving, and `http333d`.

# C++23 Thread Pool

### A lightweight, header only thread pool implemented as a learning project to explore modern C++ concurrency and task scheduling

## Features
1. Fixed size worker thread pool
2. Thread safe FIFO task queue
3. Efficient waiting using `std::condition_variable`
4. Move only task storage using `std::move_only_function`
5. Automatic return type deduction
6. Perfect forwarding and type erasure
7. Result and exception propagation using `std::future`
8. Graceful shutdown with pending task completion

## Requirements

A C++23 compiler and standard library supporting `std::move_only_function`
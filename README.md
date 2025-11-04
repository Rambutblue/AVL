# Iterative AVL Tree Implementation

This project is a C++ template implementation of a self-balancing binary search tree (BST), specifically an **AVL Tree**. The entire implementation, including insertion, deletion, and rebalancing operations, is done **iteratively** (without recursion) using parent pointers.

The file `main.cpp` contains the complete `Tree<T>` template class, along with a comprehensive test harness (`Tester`) to verify correctness against `std::set`, check AVL balance properties, and validate parent/child pointers.

## Building and Running

The `main.cpp` file is self-contained and can be compiled with a C++17 (or newer) compiler.

### Build Command

```bash
g++ -std=c++17 -o avl_test main.cpp -Wall -Wextra
```

### Run

```bash
./avl_test
```

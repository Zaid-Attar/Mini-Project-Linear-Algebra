# Build and Test Guide

This guide walks you through building and running the **FieldElement** demo and unit tests on Linux/macOS.

---

## Prerequisites

Ensure you have a C++17 compatible compiler and (optionally) CMake installed:
- **Compiler:** `g++` (version 8+) or `clang++` (version 7+)
- **Build System:** `cmake` (version 3.16+; optional if using direct compiler commands)

Check your installed versions:
```bash
g++ --version
cmake --version
```

---

## Method 1: Using CMake (Recommended)

Run all commands from the `field-element` directory:
```bash
cd /home/trushant/trushant/Mini-Project-Linear-Algebra-/field-element
```

### 1. Configure and Build
```bash
# 1. Generate the build directory and Makefiles
cmake -B build

# 2. Compile both the demo and the test executables
cmake --build build
```

### 2. Run the Demo
```bash
./build/field_element_demo
```
**Expected Output:**
```text
========================================
 FieldElement Demo (Finite Field F_7)  
========================================

Field modulus: 7
a = 5
b = 4
c = 3

Addition:       5 + 4 mod 7 = 2
Subtraction:    3 - 5 mod 7 = 5
Multiplication: 3 * 5 mod 7 = 1
Negation:      -3 mod 7     = 4

Multiplicative inverse of 3 mod 7 via Extended Euclid: 5
Verification: 3 * 5 mod 7 = 1
Division: 3 / 5 mod 7 = 2
Verification: (3 / 5) * 5 mod 7 = 3

Handling zero inversion:
  Successfully caught expected error: Cannot compute multiplicative inverse of zero
```

### 3. Run the Unit Tests

You can run the tests in two ways:

**Option A — Direct test executable:**
```bash
./build/test_field_element
```
**Expected Output:**
```text
Running FieldElement tests...
  [PASS] Section 6 Checklist for F_7
  [PASS] Field axioms and exhaustive inverse checks for F_11
All tests passed successfully!
```

**Option B — Using CTest:**
```bash
ctest --test-dir build --output-on-failure
```
**Expected Output:**
```text
    Start 1: test_field_element
1/1 Test #1: test_field_element ...............   Passed    0.00 sec

100% tests passed out of 1
```

---

## Method 2: Direct Compilation with `g++` (Without CMake)

Because `FieldElement` is a **header-only** component, you can compile and run directly with `g++` using `-Iinclude`:

### 1. Build and Run the Demo
```bash
# Compile
g++ -std=c++17 -Wall -Wextra -Iinclude examples/field_element_demo.cpp -o field_element_demo

# Run
./field_element_demo
```

### 2. Build and Run the Tests
```bash
# Compile
g++ -std=c++17 -Wall -Wextra -Iinclude tests/test_field_element.cpp -o test_field_element

# Run
./test_field_element
```

---

## Clean Rebuilding

To clean and start fresh:
```bash
# Clean build artifacts
rm -rf build field_element_demo test_field_element

# Reconfigure and build
cmake -B build
cmake --build build
```

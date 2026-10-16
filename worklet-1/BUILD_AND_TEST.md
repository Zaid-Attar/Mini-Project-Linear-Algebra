# Build and Test Guide

This guide walks you through building, testing, and running all demos for the **LASC Worklet-1** library.

---

## Prerequisites

Ensure you have a C++17 compatible compiler and CMake:
- **Compiler:** `g++` (version 8+) or `clang++` (version 7+)
- **Build System:** `cmake` (version 3.16+)

Check versions:
```bash
g++ --version
cmake --version
```

---

## 1. Building and Running with CMake (Recommended)

Run all commands from the `worklet-1` directory:
```bash
cd /home/trushant/trushant/Mini-Project-Linear-Algebra-/worklet-1
```

### Configure and Build
```bash
# Release build (default)
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

### Run All Unit and Integration Tests via CTest
```bash
ctest --test-dir build --output-on-failure
```

### Run Tests by Label
```bash
# Run unit tests only (< 0.1s)
ctest --test-dir build -L unit --output-on-failure

# Run large-scale prime and dimension ladder tests (< 0.3s)
ctest --test-dir build -L large --output-on-failure

# Run all 7 demos as smoke verification (< 0.05s)
ctest --test-dir build -L demo --output-on-failure
```

---

## 2. Sanitizer Verification (ASan + UBSan)

Verify memory safety, absence of undefined behavior, and zero memory leaks:
```bash
cmake -B build_asan -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-sanitize-recover=all -O1"
cmake --build build_asan -j
ctest --test-dir build_asan --output-on-failure
```

---

## 3. Running Demos

All 7 demos can be run directly from the build directory:

```bash
# 1. Field Element Demo (F_7 tables, inverses, error catching)
./build/field_element_demo
./build/field_element_demo --prime 11

# 2. Vector Demo (F_31 vector algebra, F_7 wrap-around, float comparison)
./build/vector_demo

# 3. Matrix Demo (Transpose, F_7 / F_11 products, vector conversions)
./build/matrix_demo

# 4. Large Prime Demo (2^31 .. 2^63 primes, Fermat checks, 128-bit vs naive overflow)
./build/large_prime_demo

# 5. Float vs Finite Field Demo (Precision loss breakdown vs exact modular arithmetic)
./build/float_vs_field_demo

# 6. Scaling Demo (O(n^3) matrix multiplication timing ladder)
./build/scaling_demo
./build/scaling_demo --stress

# 7. End-to-End Pipeline Walkthrough
./build/pipeline_demo
```

---

## 4. Test Runner CLI Flags & Environment Variables

Direct test executables support command-line flags and environment variables:

```bash
# Filter tests by substring
./build/test_field_element --filter "Inverse"

# Verbose output
./build/test_vector --verbose

# List registered tests
./build/test_matrix --list
```

Environment variables:
- `LASC_TEST_SEED`: Override deterministic 64-bit seed (default: `0x9E3779B97F4A7C15`).
- `LASC_TEST_SCALE`: Multiplier for randomized iteration counts (e.g. `LASC_TEST_SCALE=5`).
- `LASC_TEST_STRESS`: Enable stress dimensions (vectors up to $10^6$, matrices up to $256 \times 256$):
  ```bash
  LASC_TEST_STRESS=1 ctest --test-dir build -L large
  ```

---

## 5. Direct Compilation with `g++` (Without CMake)

Because LASC is header-only, individual test files and demos can be compiled directly:
```bash
# Compile a test suite
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude -Itests tests/test_field_element.cpp -o test_field_element
./test_field_element

# Compile a demo
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude -Iexamples -Itests examples/pipeline_demo.cpp -o pipeline_demo
./pipeline_demo
```

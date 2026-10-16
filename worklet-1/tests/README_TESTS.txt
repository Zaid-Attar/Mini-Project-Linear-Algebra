================================================================================
 LASC Test Module & Test Suite Documentation (Worklet-1)
================================================================================

1. OVERVIEW & TEST TIERS
--------------------------------------------------------------------------------
The LASC test suite provides comprehensive verification of the finite-field
and linear-algebra library using a custom, zero-dependency C++17 framework.

Test Suites:
  - test_field_element       : Tiers S & M prime normalization, operations, and axioms
  - test_field_laws          : Exhaustive & random field axiom validation and Frobenius
  - test_field_element_large : Tier L prime verification (2^32 <= P <= 2^63 - 1)
  - test_vector              : Vector constructors, arithmetic, bounds checking, conversions
  - test_vector_large        : Dimension ladder (1 to 10,000; up to 1,000,000 with stress)
  - test_matrix              : Matrix operations, transposition, matrix-vector multiplication
  - test_matrix_large        : Matrix scaling ladder, rectangular multiplications, associativity
  - test_interop             : Cross-module end-to-end integration and system solving
  - odr_test                 : One-Definition-Rule link test across multiple translation units

Prime Tiers:
  - Tier S : P < 2^31 (e.g. 2, 3, 5, 7, 11, ..., 2147483647). Products fit signed 64-bit.
  - Tier M : 2^31 <= P < 2^32 (e.g. 2147483659, 4294967291). Requires unsigned 64-bit.
  - Tier L : P >= 2^32 (e.g. 4294967311, 2^61 - 1, 2^62 - 57, 2^63 - 25). Requires 128-bit reduction.

2. HOW TO RUN
--------------------------------------------------------------------------------
A. CMake & CTest:
   cmake -B build -DCMAKE_BUILD_TYPE=Release
   cmake --build build -j
   ctest --test-dir build --output-on-failure

B. By Label:
   ctest --test-dir build -L unit      # Fast unit tests (< 0.1s)
   ctest --test-dir build -L large     # Large prime / matrix ladder tests (< 0.3s)
   ctest --test-dir build -L demo      # Smoke tests executing all 7 demos (< 0.05s)

C. Sanitizer Run (ASan + UBSan):
   cmake -B build_asan -DCMAKE_BUILD_TYPE=Debug \
     -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-sanitize-recover=all -O1"
   cmake --build build_asan -j
   ctest --test-dir build_asan --output-on-failure

D. Direct Execution:
   ./build/test_field_element
   ./build/test_vector --verbose
   ./build/test_matrix --filter "Multiplication"

3. ENVIRONMENT VARIABLES
--------------------------------------------------------------------------------
  - LASC_TEST_SEED   : Set custom 64-bit RNG seed (default: 0x9E3779B97F4A7C15).
  - LASC_TEST_SCALE  : Multiplier for randomized iteration counts (default: 1).
  - LASC_TEST_STRESS : Set to 1 to run extreme dimension tests (vectors up to 10^6,
                       matrices up to 256x256).

4. MAXIMUM SUPPORTED PRIME MODULUS (V8)
--------------------------------------------------------------------------------
Due to signed int64_t conversion within modular normalization and Extended Euclidean
inversion, the practical ceiling for modulus P is:
    P <= 2^63 - 1 (e.g., 9223372036854775783)

5. PINNED BEHAVIORS (V6)
--------------------------------------------------------------------------------
The test suite explicitly pins the following design choices:
  - Vector == Vector with different sizes returns false (never throws).
  - Matrix == Matrix with different shapes returns false (never throws).
  - Matrix(0, 0) and Matrix(0, c) throw MatrixDimensionError.
  - Matrix(empty_grid) throws MatrixDimensionError.
  - Matrix(r, c) indexing out of bounds throws std::out_of_range.
  - Vector[i] and Vector.at(i) out of bounds throw std::out_of_range.
  - FieldElement::from_canonical(v) enforces v < P assertion in debug mode.
  - detail::extended_euclid_inverse(a, m) with gcd(a, m) != 1 throws std::runtime_error.
================================================================================

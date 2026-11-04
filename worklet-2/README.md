# Worklet 2 Phase 4 Verification

This directory contains the Phase 4 test and benchmark setup for the
header-only C++17 linear algebra library. The implementation APIs were kept
unchanged.

## Quick verification

Run these commands from the repository root. Use fresh build directories so
old CMake caches do not affect the result.

### GCC tests and benchmarks

```sh
cmake -S worklet-2 -B worklet-2/build-gcc \
  -DCMAKE_CXX_COMPILER=g++ \
  -DCMAKE_BUILD_TYPE=Release \
  -DLASC_PHASE4_TESTS=ON \
  -DLASC_PHASE4_BENCHMARKS=ON
cmake --build worklet-2/build-gcc --parallel
ctest --test-dir worklet-2/build-gcc --output-on-failure
worklet-2/build-gcc/phase4_benchmark \
  --benchmark_repetitions=10 \
  --benchmark_report_aggregates_only=false
```

### Clang tests

```sh
cmake -S worklet-2 -B worklet-2/build-clang \
  -DCMAKE_CXX_COMPILER=clang++ \
  -DCMAKE_BUILD_TYPE=Release \
  -DLASC_PHASE4_TESTS=ON \
  -DLASC_PHASE4_BENCHMARKS=OFF
cmake --build worklet-2/build-clang --parallel
ctest --test-dir worklet-2/build-clang --output-on-failure
```

The measured verification completed successfully with:

```text
GCC 15.2.0:       12/12 tests passed
Clang 21.1.8:     12/12 tests passed
```

CTest executes the GoogleTest cases. GoogleTest covers field axioms over
GF(7), rank, Gaussian elimination/RREF, determinant, inverse, solve,
dimension errors, singular matrices, pivot swaps, and integration behavior.

## Coverage report

Build and run the test suite with GCC coverage instrumentation:

```sh
cmake -S worklet-2 -B worklet-2/build-coverage \
  -DCMAKE_CXX_COMPILER=g++ \
  -DLASC_PHASE4_TESTS=ON \
  -DLASC_PHASE4_BENCHMARKS=OFF \
  -DLASC_PHASE4_COVERAGE=ON
cmake --build worklet-2/build-coverage --parallel
ctest --test-dir worklet-2/build-coverage --output-on-failure

lcov --rc branch_coverage=1 \
  --capture --directory worklet-2/build-coverage \
  --output-file worklet-2/build-coverage/coverage.info \
  --ignore-errors mismatch,unused,inconsistent
lcov --rc branch_coverage=1 \
  --remove worklet-2/build-coverage/coverage.info \
  '*/_deps/*' '/usr/*' \
  --output-file worklet-2/build-coverage/project-coverage.info \
  --ignore-errors mismatch,unused,inconsistent
genhtml --rc branch_coverage=1 \
  worklet-2/build-coverage/project-coverage.info \
  --output-directory worklet-2/build-coverage/coverage-html \
  --ignore-errors inconsistent,corrupt
```

Open `worklet-2/build-coverage/coverage-html/index.html`.

The measured filtered project result was:

```text
Lines:     91.4% (383/419)
Functions: 96.0% (95/99)
Branches:  36.9% (551/1492)
```

Line coverage met the 90% target. Branch coverage did not meet the 90%
target; report this limitation rather than presenting the line percentage as
branch coverage.

## Performance graph and raw data

The benchmark uses valid upper-triangular matrices over GF(101) with unit
diagonal. These matrices are invertible, so they are valid inputs for
determinant, Gaussian elimination, Gauss-Jordan/RREF, inverse, rank, and
solve. Google Benchmark runs each size ten times for `n = 50, 100, 150, 200`
and reports mean and standard deviation.

The current comparison uses reproducible dense matrices. Each size is
generated with `std::mt19937` using the fixed seed `0x5EED + n`, and generation
repeats until the matrix has a nonzero determinant over GF(101). A deterministic
right-hand side is derived from the matrix and a known solution vector. Matrix
generation and one-time correctness validation happen before Google Benchmark's
timed loop. The const input is never mutated; every operation creates its own
working copy or augmented matrix.

The dense run validates Gaussian elimination's upper-triangular output, full
rank, nonzero determinant, identity RREF, inverse multiplication, and the
known solve result before timing.

The dense comparison was run with:

```sh
cmake --build worklet-2/build-performance-eval --parallel
worklet-2/build-performance-eval/phase4_benchmark \
  --benchmark_repetitions=10 \
  --benchmark_report_aggregates_only=true \
  --benchmark_format=json \
  --benchmark_out=worklet-2/build-performance-eval/benchmark-results-dense.json
```

Dense-run artifacts:

- `build-performance-eval/benchmark-results-dense.json`
- `build-performance-eval/performance-execution-times-dense.csv`
- `build-performance-eval/performance-graph-dense-log-log.svg`

Generate machine-readable results:

```sh
worklet-2/build-gcc/phase4_benchmark \
  --benchmark_repetitions=10 \
  --benchmark_report_aggregates_only=true \
  --benchmark_format=json \
  --benchmark_out=worklet-2/build-performance-eval/benchmark-results-dense.json
```

The graph is a performance artifact, not an LCOV coverage graph. At `n=200`,
the measured Release GCC means in the execution-time CSV are:

```text
determinant:          17.265351 ms
gaussian_elimination: 19.026817 ms
rref:                 25.519464 ms
inverse:              67.096361 ms
rank:                 21.396921 ms
solve:                26.387996 ms
```

## Evaluation summary

| Requirement | Result |
|---|---|
| Correctness | Met: GCC and Clang both passed 12/12 tests |
| Performance under 1 second at n=200 | Met: all three measured means were below 1 second |
| 90% line coverage | Met: 91.4% |
| 90% branch coverage | Not met: 36.9% |
| GCC and Clang C++17 portability | Met: both configured, compiled, and passed tests |

GoogleTest and Google Benchmark are downloaded by CMake `FetchContent` during
configuration. CMake requires C++17 and disables compiler extensions.

# LASC: Linear Algebra Library for Secure Computation

LASC is a standard, modern C++17 header-only library implementing finite field arithmetic over Galois fields $\mathbb{F}_p$, vector and matrix algebra, exact linear algebra algorithms, and privacy-preserving multi-party secure computation primitives (additive secret sharing and Beaver triples).

---

## Architecture & Design Decision

### Modular Design with Umbrella Master Header
The library maintains a **modular architecture** split across clean header files rather than a single monolithic file, following modern C++ standard library design principles:

1. **Separation of Concerns & Modularity**: Core mathematical representations (`field_element.hpp`, `vector.hpp`, `matrix.hpp`) remain decoupled from algorithmic solvers (`gaussian.hpp`, `inverse.hpp`, `solve.hpp`) and cryptographic protocols (`secret_sharing.hpp`, `beaver_triple.hpp`, etc.).
2. **Compile-time Efficiency**: Downstream code needing only core types (such as `Matrix<T>` or `FieldElement<P>`) does not pay the compilation overhead or include burden of PRNGs, Beaver triples, or Gaussian elimination.
3. **Best of Both Worlds via `lasc.hpp`**: For convenience, users can include the umbrella master header `#include <lasc/lasc.hpp>` (or `#include "lasc.hpp"`), which brings in all 3 layers and exposes the top-level `SCEngine` and `Verifier` controllers.
4. **Preserved Logic & Testability**: Each sub-module maintains its original tested logic without risk of circular dependencies or accidental regressions.

---

## Module Overview

| Layer | Header | Description |
|---|---|---|
| **Layer 1: Core Algebra** | [`field_element.hpp`](field_element.hpp) | Constant-prime finite field $\mathbb{F}_p$ arithmetic with extended Euclidean inverse. |
| | [`vector.hpp`](vector.hpp) | Fixed-dimension mathematical vector over any field type. |
| | [`matrix.hpp`](matrix.hpp) | 2D matrix class with addition, scaling, and matrix multiplication. |
| **Layer 2: Linear Algebra** | [`utility.hpp`](utility.hpp) | Grid conversion helpers, exceptions (`SingularMatrixError`), and pivot verification. |
| | [`gaussian.hpp`](gaussian.hpp) | Gaussian elimination and Gauss-Jordan row reduction to RREF. |
| | [`rank.hpp`](rank.hpp) | Matrix rank calculation via pivot counting. |
| | [`determinant.hpp`](determinant.hpp) | Exact determinant over $\mathbb{F}_p$ via row reduction and swap tracking. |
| | [`inverse.hpp`](inverse.hpp) | Matrix inversion via Gauss-Jordan elimination on augmented matrix $[A \mid I]$. |
| | [`solve.hpp`](solve.hpp) | Linear system solver $Ax = b$ via augmented system reduction. |
| **Layer 3: Secure Computation** | [`secret_sharing.hpp`](secret_sharing.hpp) | Additive secret sharing of scalars, vectors, and matrices across $n \ge 2$ parties. |
| | [`secure_addition.hpp`](secure_addition.hpp) | Share-wise secure addition ($0$ communication rounds). |
| | [`beaver_triple.hpp`](beaver_triple.hpp) | Beaver triple generation ($w = u \cdot v$) for interactive multiplication. |
| | [`private_inner_product.hpp`](private_inner_product.hpp) | Secure inner product $\langle x, y \rangle$ revealing only the scalar result. |
| | [`private_matrix_product.hpp`](private_matrix_product.hpp) | Secure matrix multiplication $A \cdot B$ over additive shares. |
| | [`verify.hpp`](verify.hpp) | Verification engine validating secure results against plaintext computation. |
| **Unified Controller** | [`lasc.hpp`](lasc.hpp) | Umbrella master header exposing `lasc::SCEngine<P>` and `lasc::Verifier<P>`. |

---

## Quick Start / Usage

### 1. Including in Your Project

You can include individual components:
```cpp
#include <lasc/field_element.hpp>
#include <lasc/matrix.hpp>
```
Or include the entire library at once:
```cpp
#include <lasc/lasc.hpp>
```

### 2. CMake Integration

Add `lasc` to your project via `add_subdirectory()`:
```cmake
add_subdirectory(lasc)

add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE lasc::lasc)
```
Or include the directory directly:
```cmake
target_include_directories(my_app PRIVATE path/to/lasc)
```

### 3. Example Code
```cpp
#include <iostream>
#include <lasc/lasc.hpp>

using namespace lasc;

int main() {
    constexpr uint64_t P = 97;
    using Field = FieldElement<P>;

    // Matrix & Vector over GF(97)
    Matrix<Field> A({{Field(3), Field(1)}, {Field(1), Field(2)}});
    Vector<Field> b({Field(9), Field(8)});

    // Solve Ax = b
    Vector<Field> x = solve(A, b);

    // 3-Party Additive Secret Sharing
    auto shares = SCEngine<P>::share(x, 3);
    auto reconstructed = SCEngine<P>::reconstruct(shares);

    std::cout << "Reconstructed: [" << reconstructed[0] << ", " << reconstructed[1] << "]\n";
    return 0;
}
```

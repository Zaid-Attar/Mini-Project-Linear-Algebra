# LASC: Linear Algebra Library for Secure Computation

[![C++17 Standard](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://en.wikipedia.org/wiki/C%2B%2B17)
[![CMake Build](https://img.shields.io/badge/CMake-3.14%2B-brightgreen.svg)](https://cmake.org/)
[![CTest Suite](https://img.shields.io/badge/Tests-8%2F8%20Passed%20(100%25)-success.svg)](tests/)
[![License](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)

**COEP Mini Project 16**  
*A modern, unified C++17 library for exact linear algebra over finite fields $\mathbb{F}_p$, featuring Zero-Knowledge Additive Secret Sharing, Beaver-Triple Multi-Party Computation, a Layman-Proof Interactive Simulation Interface, and Multi-Laptop Distributed Networking.*

---

## Table of Contents
1. [Key Features & Architecture](#key-features--architecture)
2. [Project & Library Structure](#project--library-structure)
3. [Quick Start: One-Click Demo](#quick-start-one-click-demo)
4. [Layman-Proof Interactive Simulation](#layman-proof-interactive-simulation)
5. [Multi-Laptop Distributed ZK Demonstration](#multi-laptop-distributed-zk-demonstration)
6. [C++ Library Integration & CMake Packaging](#c-library-integration--cmake-packaging)
7. [C++ Command Line Interface (CLI)](#c-command-line-interface-cli)
8. [Testing & Verification](#testing--verification)

---

## Key Features & Architecture

The library is organized into three decoupled mathematical layers with an umbrella master header `<lasc/lasc.hpp>`:

```
                  +---------------------------------------------------+
                  |            Unified Controller: lasc.hpp           |
                  |          lasc::SCEngine<P> & Verifier<P>          |
                  +---------------------------------------------------+
                                            |
         +----------------------------------+----------------------------------+
         |                                  |                                  |
         v                                  v                                  v
+-----------------------+        +-----------------------+        +-----------------------+
|  Layer 1: Core Field  |        |  Layer 2: Lin Algebra |        |  Layer 3: Secure MPC  |
|-----------------------|        |-----------------------|        |-----------------------|
| • FieldElement<P>     | -----> | • Gaussian / RREF     | -----> | • Additive Sharing    |
| • Vector<T>           |        | • Matrix Rank         |        | • 0-Comm Secure Add   |
| • Matrix<T>           |        | • Determinant mod P   |        | • Beaver Triples      |
| • Extended Euclidean  |        | • Matrix Inversion    |        | • Private Dot Product |
|   Multiplicative Inv  |        | • Linear Solver Ax=b  |        | • Private Matrix Mul  |
+-----------------------+        +-----------------------+        +-----------------------+
```

### Why Finite Fields $\mathbb{F}_p$?
Floating-point numbers in cryptographic computing suffer from precision loss, rounding errors, and side-channel leakage. LASC operates over exact Galois prime fields $\mathbb{F}_p$ (e.g. $\mathbb{F}_{97}$). Arithmetic wraps around modularly without overflow or loss of precision.

### Information-Theoretic Security
In Additive Secret Sharing, a secret $S \in \mathbb{F}_p$ is partitioned into $n$ shares:
$$S = s_1 + s_2 + \dots + s_n \pmod P$$
Each share $s_i$ on its own is uniformly distributed noise. Without the remaining shares, an eavesdropper or adversarial node has **zero probability of guessing the secret beyond random chance ($1/P$)**.

### Donald Beaver's Multiplication Protocol
Adding secret shares is non-interactive ($0$ network communication). Multiplication of shared secrets requires Beaver triples $(u, v, w)$ where $w = u \cdot v \pmod P$. Parties broadcast blinded values $d = a - u$ and $e = b - v$, which leak zero knowledge because they are one-time-padded, and compute the product shares locally without decrypting.

---

## Project & Library Structure

```
Mini-Project-Linear-Algebra/
├── include/                     # Standard public C++ library headers
│   └── lasc/
│       ├── beaver_triple.hpp    # Beaver triple generation & multiplication
│       ├── determinant.hpp     # Exact determinant via Gaussian row swaps
│       ├── field_element.hpp    # GF(P) arithmetic & Extended Euclidean algorithm
│       ├── gaussian.hpp         # Gaussian elimination & Gauss-Jordan RREF
│       ├── inverse.hpp          # Augmented matrix inversion [A | I]
│       ├── lasc.hpp             # Umbrella master header (SCEngine & Verifier)
│       ├── matrix.hpp           # 2D Matrix algebra over any field
│       ├── private_inner_product.hpp # Private dot product <x, y>
│       ├── private_matrix_product.hpp # Secure matrix product A * B
│       ├── rank.hpp             # Rank computation via pivot count
│       ├── secret_sharing.hpp   # Scalar, vector, matrix additive sharing
│       ├── secure_addition.hpp  # Zero-communication share-wise addition
│       ├── solve.hpp            # Linear system solver Ax = b
│       ├── utility.hpp          # Grid conversions & exception definitions
│       ├── vector.hpp           # Fixed-dimension mathematical vector
│       └── verify.hpp           # Mathematical correctness validator
├── lasc/                        # Backward-compatibility forwarding headers
├── src/
│   └── lasc_cli.cpp             # High-performance C++ CLI & JSON engine
├── tests/                       # Unit tests integrated with CTest
│   ├── test_framework.hpp       # Zero-dependency test assertions
│   ├── test_field_element.cpp   # Field arithmetic & field axioms
│   ├── test_vector.cpp          # Vector operations & dimension errors
│   ├── test_matrix.cpp          # Matrix multiplication & indexing
│   ├── test_linear_algebra.cpp  # Rank, Det, Inverse, Solver
│   └── test_secure_computation.cpp # Secret sharing, Beaver triples, verification
├── examples/                    # Standalone C++ showcase programs
│   ├── showcase_library_usage.cpp
│   ├── similarity_demo.cpp
│   └── full_pipeline_demo.cpp
├── web/                         # Layman-Proof Interactive GUI
│   ├── index.html               # Modern reactive dashboard
│   ├── style.css                # Polished dark-mode styling
│   └── app.js                   # Interactive sandboxes & SSE client
├── network/                     # Multi-Laptop Distributed Engine
│   ├── server.py                # Network coordinator & HTTP/SSE server
│   ├── party_node.py            # Lightweight client node for secondary laptops
│   └── mpc_protocol.py          # Multi-party protocol state machine
├── run_demo.sh                  # One-click demo launch script
└── CMakeLists.txt               # CMake build and install configuration
```

---

## Quick Start: One-Click Demo

Run the automated script to build the C++ library, execute tests, and launch the server:

```bash
./run_demo.sh
```

Then open your browser at:
👉 **`http://localhost:8080`**

---

## Layman-Proof Interactive Simulation

The web interface is designed specifically for presentations and project reviews:

1. **Interactive Sandbox**:
   - **Secret Sharing & Hacker Attack**: Enter any private number or vector. See it split into noise. Click **"🕵️ Hacker View"** to simulate an adversary stealing Bob's share, showing mathematical proof that every candidate value has identical probability ($1/97$).
   - **0-Communication Secure Addition**: Watch nodes add shares locally without network packets.
   - **Beaver Triple Private Dot Product**: Step-by-step visual animation through offline triples, masked broadcast, and local reconstruction.
   - **Linear Equation Solver ($Ax = b$)**: Exact solution computed over $\mathbb{F}_{97}$ and immediately distributed into secret shares.
2. **Real-World Scenarios**:
   - **Scenario 1: Collaborative Customer Similarity**: Company A (e.g. Uber) and Company B (e.g. Spotify) compute dot similarity $[3, 7, 2] \cdot [4, 1, 5] = 29 \pmod{97}$ without leaking customer records.
   - **Scenario 2: Blind Salary Averaging**: 3 colleagues calculate their total compensation ($75k, 82k, 91k$) with zero salary disclosure.
   - **Scenario 3: Confidential Medical Diagnosis**: Evaluate diagnostic model weights $A$ against confidential patient symptoms $b$.
3. **Plain-English Layman Explanations**:
   - Collapsible cards explain complex cryptography in plain English with analogies like bank vault keys and noise-canceling headphones.

---

## Multi-Laptop Distributed ZK Demonstration

Demonstrate true Multi-Party Computation running across **2 or 3 separate physical laptops**:

### Setup:
1. Connect all laptops to the same **Wi-Fi network** (or a phone hotspot).
2. Start the coordinator on **Laptop 1**:
   ```bash
   ./run_demo.sh
   ```
   The terminal will print your local IP, for example: `http://192.168.1.5:8080`.

### Method A: Browser UI on Secondary Laptops
- On **Laptop 2**: Open `http://192.168.1.5:8080` in Chrome/Safari and select **Participant 2 (Bob)**.
- On **Laptop 3**: Open `http://192.168.1.5:8080` and select **Participant 3 (Charlie)**.
- On **Laptop 1**: Click **"🚀 Trigger Distributed MPC"**.
- Watch all three laptop screens update simultaneously as shares are dispatched and masked differences are exchanged!

### Method B: Terminal Client on Secondary Laptops
Secondary laptops don't need C++ installed—they can join directly via Python:
- On **Laptop 2**:
  ```bash
  python3 network/party_node.py --host 192.168.1.5:8080 --party 1 --name "Bob (Laptop 2)"
  ```
- On **Laptop 3**:
  ```bash
  python3 network/party_node.py --host 192.168.1.5:8080 --party 2 --name "Charlie (Laptop 3)"
  ```
- On **Laptop 1**: Click **"🚀 Trigger Distributed MPC"** (or make an HTTP request). Each laptop terminal logs its received shares, masked difference calculation, and final verified result!

---

## C++ Library Integration & CMake Packaging

### 1. Using via `include/` (Header-Only)
Simply add `include` to your compiler search path:
```cpp
#include <lasc/lasc.hpp>

int main() {
    using Field = lasc::FieldElement<97>;
    lasc::Matrix<Field> A({{Field(3), Field(1)}, {Field(1), Field(2)}});
    lasc::Vector<Field> b({Field(9), Field(8)});
    lasc::Vector<Field> x = lasc::solve(A, b);
    auto shares = lasc::share(x, 3);
    auto reconstructed = lasc::reconstruct(shares);
    return 0;
}
```

### 2. Using via `add_subdirectory` in CMake
```cmake
add_subdirectory(path/to/Mini-Project-Linear-Algebra)
target_link_libraries(my_project PRIVATE lasc::lasc)
```

### 3. System-Wide Installation
```bash
mkdir build && cd build
cmake ..
cmake --build .
sudo cmake --install .
```
After installation, any external CMake project can locate the library:
```cmake
find_package(lasc REQUIRED)
target_link_libraries(my_project PRIVATE lasc::lasc)
```

---

## C++ Command Line Interface (CLI)

The compiled binary `build/lasc_cli` allows direct execution and JSON scripting:

```bash
# Run similarity showcase
./build/lasc_cli --demo similarity

# Private inner product with JSON output
./build/lasc_cli --op dot --v1 "3,7,2" --v2 "4,1,5" --parties 3 --json

# Exact linear system solve Ax = b over GF(97)
./build/lasc_cli --op solve --mat "3,1;1,2" --vec "9,8" --json

# Private matrix multiplication
./build/lasc_cli --op matmul --matA "1,2;3,4" --matB "2,0;1,2" --parties 3 --json
```

---

## Testing & Verification

The test suite thoroughly verifies all mathematical invariants, dimension errors, and protocol correctness:

```bash
cd build
ctest --output-on-failure
```

Output:
```
    Start 1: test_field_element
1/8 Test #1: test_field_element ...............   Passed    0.41 sec
    Start 2: test_vector
2/8 Test #2: test_vector ......................   Passed    0.41 sec
    Start 3: test_matrix
3/8 Test #3: test_matrix ......................   Passed    0.41 sec
    Start 4: test_linear_algebra
4/8 Test #4: test_linear_algebra ..............   Passed    0.43 sec
    Start 5: test_secure_computation
5/8 Test #5: test_secure_computation ..........   Passed    0.43 sec
    Start 6: test_showcase
6/8 Test #6: test_showcase ....................   Passed    0.43 sec
    Start 7: test_similarity
7/8 Test #7: test_similarity ..................   Passed    0.42 sec
    Start 8: test_pipeline
8/8 Test #8: test_pipeline ....................   Passed    0.44 sec

100% tests passed out of 8
```

# Worklet 3: Secure Computation Primitives

**Project:** Development of a Linear Algebra Library for Secure Computation  
**Group:** UGPCSE-14  
**Team Members:**  
- Aastha Desai (642515001)  
- Mahek Shaikh (642515009)  
- Pratik Kumbhar (642515012)  

---

## 1. Overview

Worklet 3 forms the top layer of the Linear Algebra Library for Secure Computation (LASC). It provides privacy-preserving computation primitives built entirely on top of the exact finite field arithmetic of Worklet 1 and the linear algebra algorithms of Worklet 2.

In this library, private values, vectors, and matrices are never held in the clear by any single party. Instead, they are split into additive secret shares modulo a prime $p$. Computations (such as additions and inner products) are executed directly on these random-looking shares. The final result is reconstructed only when agreed upon, and verified against an independent plaintext calculation.

---

## 2. Core Modules

### Module 1: Additive Secret Sharing (`secret_sharing.hpp`)
- `lasc::share(secret, n)`: Splits a scalar `FieldElement<P>`, a `Vector<FieldElement<P>>`, or a `Matrix<FieldElement<P>>` into $n$ additive shares.
- The first $n-1$ shares are generated uniformly at random from $GF(p)$.
- The $n$-th share is computed as $\text{secret} - \sum_{i=0}^{n-2} \text{share}_i \pmod p$.
- Enforces $n \ge 2$.

### Module 2: Secret Reconstruction (`secret_sharing.hpp`)
- `lasc::reconstruct(shares)`: Recovers the exact original scalar, vector, or matrix by summing all $n$ shares modulo $p$.
- Rejects empty share sets and validates dimension consistency across all share vectors/matrices.

### Module 3: Share-Wise Secure Addition (`secure_addition.hpp`)
- `lasc::secure_add(a_shares, b_shares)`: Adds two shared values, vectors, or matrices share-wise.
- **Key Property:** Because additive secret sharing is linear:
  $$\sum_{i=0}^{n-1} (a_i + b_i) = \sum a_i + \sum b_i = A + B \pmod p$$
- Each party computes their own sum locally. **Zero communication rounds** are required between parties.

### Module 4: Beaver-Triple Private Inner Product (`beaver_triple.hpp`, `private_inner_product.hpp`)
- `lasc::generate_beaver_triple<P>(n)`: Generates random $(u, v, w)$ such that $w = u \cdot v \pmod p$ and shares them across $n$ parties.
- `lasc::secure_multiply(a_shares, b_shares, triple)`: Multiplies two shared secrets securely.
  1. Each party computes masked differences $d_i = a_i - u_i$ and $e_i = b_i - v_i$.
  2. Masked values $d = a - u$ and $e = b - v$ are opened (safe because $u$ and $v$ act as one-time random pads).
  3. Parties compute product shares:
     $$z_i = w_i + e \cdot u_i + d \cdot v_i \quad (+ d \cdot e \text{ for party 0})$$
- `lasc::private_inner_product(va_shares, vb_shares)`: Computes the inner product $\langle A, B \rangle = \sum A_k \cdot B_k \pmod p$ directly on shares, accumulating terms locally and revealing **only** the final scalar result at the very end.

### Module 5: Private Matrix Product (`private_matrix_product.hpp`)
- `lasc::private_matrix_product(A_shares, B_shares)`: Extends the secure inner product to matrices.
- Computes $C(r, c)$ by securely multiplying row $r$ of $A$ with column $c$ of $B$ across the shared representations.

### Module 6: Plaintext Verification Engine (`verify.hpp`)
- `lasc::verify(secure_result, plaintext_result, throw_on_mismatch, label)`:
- Asserts that secure computations match independently derived plaintext calculations element-by-element over $GF(p)$.
- Provides detailed diagnostic output if a mismatch occurs.

---

## 3. Unified Library Interface

All components can be included with a single header:
```cpp
#include "lasc.hpp" // or #include "lasc/lasc.hpp"
```

The unified API also exposes high-level controller classes matching the project design specification:
- `lasc::SCEngine<P>`: Static interface for `share`, `reconstruct`, `secure_add`, `private_inner_product`, and `private_matrix_product`.
- `lasc::Verifier<P>`: Static interface for verifying computation outputs against plaintext expectations.

---

## 4. Test Suite (TC-W3-01 to TC-W3-18)

The test matrix implements all 18 test cases specified in the Worklet 3 Design Review:

| Test ID | Category | Description | Status |
| :--- | :--- | :--- | :--- |
| **TC-W3-01** | Functional | Split scalar FieldElement into 3 shares summing to 42 mod 97 | Passed |
| **TC-W3-02** | Functional | Split Vector into 3 share-vectors summing to [3, 7] mod 97 | Passed |
| **TC-W3-03** | Functional | Reconstruct scalar 42 from complete share set | Passed |
| **TC-W3-04** | Functional | Reconstruct share-vector [3, 7] exactly | Passed |
| **TC-W3-05** | Functional | Secure scalar addition: 42 + 30 = 72 mod 97 | Passed |
| **TC-W3-06** | Functional | Secure vector addition: [3, 7] + [4, 1] = [7, 8] mod 97 | Passed |
| **TC-W3-07** | Functional | Private inner product of [3, 7] and [4, 2] = 26 mod 97 | Passed |
| **TC-W3-08** | Functional | Private inner product with wraparound mod $p$ | Passed |
| **TC-W3-09** | Functional | Plaintext verification check matches expected | Passed |
| **TC-W3-10** | Boundary | Boundary secrets $0$ and $p - 1$ shared and reconstructed | Passed |
| **TC-W3-11** | Boundary | Minimum allowed parties $n = 2$ | Passed |
| **TC-W3-12** | Boundary | Boundary vector dimensions (length 1 and length 100) | Passed |
| **TC-W3-13** | Error Handling | Error thrown when $n < 2$ passed to `share()` | Passed |
| **TC-W3-14** | Error Handling | Error thrown when empty share set passed to `reconstruct()` | Passed |
| **TC-W3-15** | Error Handling | Dimension mismatch detected and handled via `VectorDimensionError` | Passed |
| **TC-W3-16** | Type Safety | Cross-modulus mixing rejected at compile time via template parameters | Passed |
| **TC-W3-17** | Security | Single shares in isolation are uniformly random in $GF(p)$ | Passed |
| **TC-W3-18** | Integration | End-to-end integration with Worklet 1 types and Worklet 2 algorithms | Passed |

---

## 5. Demos

1. **Company Customer Similarity Demo (`examples/similarity_demo.cpp`)**:
   Two companies compute similarity score $\langle [3, 7, 2], [4, 1, 5] \rangle = 29 \pmod{97}$ on secret shares with zero exposure of underlying private customer vectors.
   ```bash
   g++ -std=c++14 -I include -I worklet-1/include -I worklet-1/include/lasc -I worklet-2/include -I worklet-3/include/lasc worklet-3/examples/similarity_demo.cpp -o similarity_demo.exe
   ./similarity_demo.exe
   ```

2. **Full Pipeline Demo (`examples/full_pipeline_demo.cpp`)**:
   Solves a linear system $Ax = b$ using Worklet 2 algorithms, feeds the result into Worklet 3 secret sharing, adds a query vector securely, computes a private inner product, and verifies correctness.
   ```bash
   g++ -std=c++14 -I include -I worklet-1/include -I worklet-1/include/lasc -I worklet-2/include -I worklet-3/include/lasc worklet-3/examples/full_pipeline_demo.cpp -o full_pipeline_demo.exe
   ./full_pipeline_demo.exe
   ```

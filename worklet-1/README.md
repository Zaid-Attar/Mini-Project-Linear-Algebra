# FieldElement — Finite Field Arithmetic in $\mathbb{F}_p$

A lightweight, header-only C++17 implementation of a finite field element ($\mathbb{F}_p$) for prime $p$. Designed for academic clarity, correctness, and ease of explanation in an oral examination / viva.

---

## 1. Mathematical Concepts

A **finite field** (or Galois field) $\mathbb{F}_p$ is an algebraic structure consisting of a finite set of $p$ elements with two binary operations: addition and multiplication, satisfying the field axioms (associativity, commutativity, identity, inverses, and distributivity).

### Canonical Representation
For a prime modulus $p$, every element $a \in \mathbb{F}_p$ is represented canonically as an integer:
$$0 \le a < p$$

Any arbitrary integer input $v \in \mathbb{Z}$ (positive or negative) is normalized into $[0, p)$ via:
$$a = ((v \bmod p) + p) \bmod p$$
This ensures signed negatives (such as $-1 \pmod 7 = 6$) are mapped correctly.

### Field Arithmetic
1. **Addition:** $(a + b) \pmod p$
2. **Subtraction:** $(a - b) \pmod p$, computed without negative wraparound as:
   $$a \ge b \implies a - b, \quad \text{else } a + p - b$$
3. **Unary Negation:**
   $$-a = \begin{cases} 0 & \text{if } a = 0 \\ p - a & \text{if } a > 0 \end{cases}$$
4. **Multiplication:** $(a \cdot b) \pmod p$, computed safely without machine-integer overflow using 128-bit promotion where available.
5. **Multiplicative Inverse:** For non-zero $a \in \mathbb{F}_p$, there exists a unique $a^{-1} \in \mathbb{F}_p$ such that:
   $$a \cdot a^{-1} \equiv 1 \pmod p$$
   Computed using the **Extended Euclidean Algorithm**.
6. **Division:** Defined as multiplication by the multiplicative inverse:
   $$a / b = a \cdot b^{-1} \pmod p \quad (b \ne 0)$$
   Division by zero is undefined and raises `lasc::DivisionByZeroError`.

---

## 2. Extended Euclidean Algorithm

Bézout's identity states that for any non-zero integers $a$ and $p$:
$$a \cdot x + p \cdot y = \gcd(a, p)$$

Since $p$ is prime and $a \ne 0$, $\gcd(a, p) = 1$. Reducing modulo $p$:
$$a \cdot x \equiv 1 \pmod p$$
Thus, $x \pmod p$ is the multiplicative inverse $a^{-1}$.

The algorithm iteratively updates remainders and Bézout coefficients:
- $r_0 = p, x_0 = 0$
- $r_1 = a, x_1 = 1$
- $q_i = \lfloor r_{i-1} / r_i \rfloor$
- $r_{i+1} = r_{i-1} - q_i \cdot r_i$
- $x_{i+1} = x_{i-1} - q_i \cdot x_i$

When $r_{k} = 0$, $r_{k-1} = \gcd(a, p) = 1$, and $x_{k-1} \pmod p$ is the normalized inverse in $[0, p)$.

---

## 3. Project Structure

```text
field-element/
├── CMakeLists.txt
├── README.md
├── implement.md
├── include/
│   └── lasc/
│       └── field_element.hpp
├── tests/
│   └── test_field_element.cpp
└── examples/
    └── field_element_demo.cpp
```

---

## 4. Building and Running

### Prerequisites
- C++17 compliant compiler (`g++` 8+ or `clang++` 7+)
- CMake $\ge 3.16$

### Build
From the `field-element` directory:
```bash
cmake -B build
cmake --build build
```

### Run Tests
```bash
# Direct binary execution
./build/test_field_element

# Or via CTest
ctest --test-dir build --output-on-failure
```

### Run Demo
```bash
./build/field_element_demo
```

---

## 5. API Summary

```cpp
#include <lasc/field_element.hpp>

using F7 = lasc::FieldElement<7>;

// Construction & Normalization
F7 a(5);           // 5 mod 7
F7 b(-1);          // 6 mod 7 (normalized)
F7 z = F7::zero(); // 0
F7 o = F7::one();  // 1

// Arithmetic
F7 sum  = a + b;   // (5 + 6) mod 7 = 4
F7 diff = a - b;   // (5 - 6) mod 7 = 6
F7 prod = a * b;   // (5 * 6) mod 7 = 2
F7 inv  = a.inverse(); // 5^-1 mod 7 = 3 (since 5 * 3 = 15 = 1 mod 7)
F7 quot = a / b;   // 5 * 6^-1 mod 7 = 2

// Error Handling
try {
  z.inverse();     // throws lasc::DivisionByZeroError
} catch (const lasc::DivisionByZeroError& e) {
  // Handled
}
```

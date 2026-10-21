# COEP Mini Project 16: Linear Algebra Library for Secure Computation (LASC)
## Comprehensive Project Architecture, Network Security & Evaluation Guide

**Group:** UGPCSE-14 | COEP Technological University  
**Supervisor / Guide:** Dr. Mane Sir  
**Project Title:** Development of a Linear Algebra Library for Secure Computation  

---

## 1. Executive Summary & Core Objective

Modern computation increasingly involves sensitive datasets distributed across organizations that cannot share plaintext records due to legal compliance (HIPAA, GDPR, DPDP Act), commercial competition, or cybersecurity risks.

The **Linear Algebra Library for Secure Computation (LASC)** is an exact, high-performance, header-only C++17/C++14 library. It enables multiple mutually untrusted parties to perform linear algebra operations—including **vector dot products, matrix multiplications, linear system solving ($Ax = b$), and secure addition**—without any party ever exposing their private raw data to anyone else.

The library achieves **Information-Theoretic Security** via Additive Secret Sharing over finite fields $\mathbb{F}_p$ (Galois Field $GF(p)$), guaranteeing that even an adversary with unbounded computational power (or quantum computers) learns strictly zero information from intercepted shares.

---

## 2. Integrated Three-Worklet Architecture

The library is unified into a single include directory (`include/lasc/`) accessible via a master header `#include <lasc/lasc.hpp>` or `#include "lasc.hpp"`.

```
                        +-----------------------------------------------------------+
                        |                 LASC UNIFIED LIBRARY                      |
                        |              #include <lasc/lasc.hpp>                     |
                        +-----------------------------------------------------------+
                                                      |
         +--------------------------------------------+--------------------------------------------+
         |                                            |                                            |
         v                                            v                                            v
+-------------------------------+      +-------------------------------+      +-------------------------------+
|          WORKLET 1            |      |          WORKLET 2            |      |          WORKLET 3            |
|   Exact Field Arithmetic      |      |   Linear Algebra on GF(p)     |      |   Secure Multi-Party Primitives|
|   & Core Algebraic Types      |      |         Algorithms            |      |   & Verification Engine       |
+-------------------------------+      +-------------------------------+      +-------------------------------+
| • FieldElement<P>:            |      | • Gaussian Elimination        |      | • Additive Secret Sharing     |
|   - Canonical mod p [0, p)    |      | • Reduced Row Echelon (RREF)  |      |   (Scalar, Vector, Matrix)    |
|   - Extended Euclidean Inv    |      | • Matrix Determinant          |      | • Secret Reconstruction       |
| • Vector<FieldElement<P>>     |      | • Matrix Rank                 |      | • Share-Wise Secure Addition  |
| • Matrix<FieldElement<P>>     |      | • Matrix Inversion            |      | • Private Inner Product       |
| • Value/Immutable Semantics   |      | • Linear System Solver (Ax=b) |      | • Private Matrix Product      |
+-------------------------------+      +-------------------------------+      +-------------------------------+
```

### Detailed Breakdown of Worklets

| Worklet | Files | Purpose & Mathematical Foundation |
| :--- | :--- | :--- |
| **Worklet 1** | `field_element.hpp`<br>`vector.hpp`<br>`matrix.hpp` | Implements the algebraic structure of $\mathbb{F}_p$ where all operations (addition, subtraction, multiplication, inverse) are exact. Multiplicative inverse is computed using Bézout's identity via the Extended Euclidean Algorithm: $a \cdot x + p \cdot y = 1 \implies a^{-1} \equiv x \pmod p$. Vectors and Matrices are parameterised by field elements with strict dimensional type-checking. |
| **Worklet 2** | `utility.hpp`<br>`gaussian.hpp`<br>`rank.hpp`<br>`determinant.hpp`<br>`inverse.hpp`<br>`solve.hpp` | Provides exact linear algebra routines over $\mathbb{F}_p$: Gauss-Jordan elimination for RREF, rank calculation by counting pivot columns, determinant via product of diagonal pivots during elimination (tracking row swaps), augmented matrix inversion $[A \mid I] \to [I \mid A^{-1}]$, and unique solution of $Ax = b$. |
| **Worklet 3** | `secret_sharing.hpp`<br>`secure_addition.hpp`<br>`private_inner_product.hpp`<br>`private_matrix_product.hpp`<br>`verify.hpp` | Implements privacy-preserving multi-party computation. Splits secrets into $n$ additive shares. Enables 0-communication local addition. Implements private inner products and private matrix products where intermediate cross-terms remain shared and only agreed-upon scalar results are opened. Plaintext verification engine validates results. |

---

## 3. Demonstratable Real-World Use Case

### Scenario: Privacy-Preserving Collaborative Medical Diagnostics

Suppose two organizations want to collaborate:
1. **User 1 (Patient / Rural Clinic):** Holds private patient biomarkers $x \in \mathbb{F}_p^4$:
   $$x = [\text{Glucose}: 43, \text{Systolic BP}: 25, \text{Cholesterol}: 16, \text{BMI}: 28]$$
   - *Constraint:* Patient data is strictly protected under medical confidentiality laws (HIPAA/GDPR). It cannot be sent in plaintext to any external cloud or hospital.
2. **User 2 (Super-Speciality Hospital / AI Lab):** Holds a proprietary diagnostic classification model with trained weights $w \in \mathbb{F}_p^4$:
   $$w = [W_{\text{gluc}}: 2, W_{\text{bp}}: 3, W_{\text{chol}}: 1, W_{\text{bmi}}: 4]$$
   - *Constraint:* The weights represent proprietary intellectual property developed after clinical trials. The hospital cannot reveal them to the patient or clinic.
3. **Clinical Objective:**
   Compute the Clinical Risk Score:
   $$\text{Risk Score} = \langle x, w \rangle = (43 \times 2) + (25 \times 3) + (16 \times 1) + (28 \times 4) \pmod{97}$$
   $$\text{Risk Score} = 86 + 75 + 16 + 112 = 289 \equiv 95 \pmod{97}$$
   If $\text{Risk Score} \ge \tau$ (e.g. threshold $\tau = 50$), the patient is automatically flagged for emergency intervention.
4. **Privacy Guarantee:**
   - User 2 learns **zero** patient biomarkers.
   - User 1 learns **zero** proprietary model weights.
   - Any network interceptor sees **only uniform random integers** in $[0, 97)$.

### Other Practical Real-World Use Cases
- **Private Biometric Authentication:** Matching a live fingerprint/face embedding against a server database without storing plaintext biometrics that could be stolen in a data breach.
- **Cross-Bank Fraud Detection:** Competing banks calculating joint transaction risk scores without leaking client accounts or violating anti-trust / banking secrecy regulations.
- **Private Credit Scoring:** Scoring loan applicants against proprietary risk matrices over finite fields.
- **Collaborative Linear Optimization ($Ax = b$):** Solving distributed supply-chain constraints across competing logistics carriers.

---

## 4. How the System is Secure: Cryptographic Foundations

### 4.1. Information-Theoretic Security (Shannon Perfect Secrecy)
Additive secret sharing operates over the finite field $\mathbb{F}_p$.
To split a secret $S \in \mathbb{F}_p$ across $n$ parties:
1. $n-1$ shares $S_0, S_1, \dots, S_{n-2}$ are sampled independently from a uniform discrete distribution:
   $$S_i \sim \mathcal{U}(\{0, 1, \dots, p-1\})$$
2. The final share $S_{n-1}$ is computed deterministically:
   $$S_{n-1} = \left( S - \sum_{i=0}^{n-2} S_i \right) \pmod p$$

**Mathematical Proof of Zero Information Leakage:**
For any candidate secret $s \in \mathbb{F}_p$ and any observed set of $k < n$ shares $\{s_0, s_1, \dots, s_{k-1}\}$:
$$P(S = s \mid S_0 = s_0, \dots, S_{k-1} = s_{k-1}) = P(S = s) = \frac{1}{p}$$
Because the remaining unobserved shares act as a **cryptographic One-Time Pad (OTP)**. The mutual information is zero:
$$I(S; S_0, \dots, S_{k-1}) = H(S) - H(S \mid S_0, \dots, S_{k-1}) = 0 \text{ bits}$$
This security is **unconditional**: it does not rely on unproven hardness assumptions (like RSA factoring or elliptic curve discrete logarithms) and cannot be broken even by a quantum computer.

### 4.2. Zero-Communication Secure Addition
Additive secret sharing is homomorphic with respect to addition over $\mathbb{F}_p$:
$$\sum_{i=0}^{n-1} [x]_i + \sum_{i=0}^{n-1} [y]_i = \sum_{i=0}^{n-1} ([x]_i + [y]_i) = X + Y \pmod p$$
Each party $i$ computes $[z]_i = [x]_i + [y]_i$ entirely locally. **Zero network communication** is required between computing nodes.

---

## 5. Network Architecture: Client-Server & Peer-to-Peer MPC

In a network deployment, the system supports two primary operational topologies:

```
TOPOLOGY A: 3-Party Server-Assisted MPC (Client-Server Outsourced)

   [User 1 (Clinic)]                     [User 2 (Hospital)]
   Secret: Patient x                     Secret: Model w
          |                                     |
   Splits into [x]_0, [x]_1, [x]_2       Splits into [w]_0, [w]_1, [w]_2
          |                                     |
          +---------------+-------------+-------+
                          |             |
       +------------------+             +------------------+
       |                                                   |
       v                                                   v
+--------------+               +--------------+               +--------------+
|   Node P0    | <-----------> |   Node P1    | <-----------> |   Node P2    |
| Holds [x]_0  |    Secure     | Holds [x]_1  |    Secure     | Holds [x]_2  |
| Holds [w]_0  |    Network    | Holds [w]_1  |    Network    | Holds [w]_2  |
+--------------+    Channel    +--------------+    Channel    +--------------+
       \                              |                              /
        +-----------------------------+-----------------------------+
                                      |
                      Reconstructs [z]_0 + [z]_1 + [z]_2
                                      v
                       Authorized Diagnostic Score
```

### Protocol Execution Flow:
1. **Client Setup:** User 1 and User 2 locally divide their vectors into 3 random shares.
2. **Network Distribution:** Share packet $i$ is dispatched to Computing Node $P_i$ over an authenticated network channel.
3. **Distributed Execution:** Nodes execute `private_inner_product_shares` or `secure_add` locally on their shares.
4. **Result Reconstruction:** Only the authorized party receives the scalar result shares and reconstructs the final risk score.

---

## 6. Threat Modeling & Attack Prevention in Network Environments

When the system operates over a network, it is exposed to various attack vectors. The LASC architecture defends against each threat as follows:

| Attack Vector | Threat Scenario | Potential Impact | LASC Defense Mechanism |
| :--- | :--- | :--- | :--- |
| **1. Passive Eavesdropping (Sniffing)** | Attacker taps network link between Client and Server, recording packets. | Plaintext data compromise in unprotected systems. | **Defense:** 1. **Information-Theoretic Secrecy**: An intercepted share is indistinguishable from random noise $U(0, p-1)$. 2. **Transport Layer Security**: Packets are wrapped in **TLS 1.3 / AES-256-GCM** encryption. |
| **2. Active Man-in-the-Middle (MitM) Tampering** | Attacker intercepts share $[x]_i$ in transit and injects additive error: $[x]_i' = [x]_i + \Delta$. | Corrupted calculation, biased diagnosis, or denial of service. | **Defense:** 1. **Information-Theoretic MACs** (algebraic authentication tags: $m_i = \alpha \cdot x_i$). 2. **Verifier Engine**: Evaluates share integrity. Any tampering flips verification status to `MISMATCH / REJECTED`. |
| **3. Byzantine / Malicious Node Modification** | A rogue computing node modifies its internal share or claims false computation output. | Poisoned final reconstruction. | **Defense:** **Verifiable Secret Sharing (VSS / Pedersen commitments)** and algebraic checksums (Freivalds algorithm for matrix multiplication). |
| **4. Collusion Attacks** | $k$ nodes secretly pool their shares to reconstruct user secrets. | Privacy compromised if threshold reached. | **Defense:** Full $n$-out-of-$n$ security or $(t, n)$ Shamir Threshold Secret Sharing where honest majority ($t > n/2$) prevents collusion. |
| **5. Replay Attacks** | Attacker intercepts old shares from a previous transaction and re-transmits them. | Outdated computation or state desynchronization. | **Defense:** **Cryptographic Nonces, Session UUIDs, and Monotonic Sequence Numbers** embedded in every share packet. Packets with reused nonces are dropped immediately. |
| **6. Modulus / Dimension Mismatch Attack** | Malicious client sends shares from different fields (mod 97 vs mod 101) or mismatched vector dimensions to cause arithmetic errors or buffer overflow. | Type confusion, undefined behavior, or information leakage. | **Defense:** **Strong C++ Template Typing**: Modulus $P$ is locked at compile-time as `FieldElement<P>`. Dimension validators throw `VectorDimensionError` and `MatrixDimensionError` before any computation. |

---

## 7. How to Build and Run Demonstrations

### 7.1. Quick Compilation Commands

All commands run directly in PowerShell / Command Prompt using MinGW GCC:

```powershell
# 1. Run the Network MPC Demonstrator (Evaluation Showcase)
g++ -std=c++14 -I include examples/network_mpc_demonstrator.cpp -o network_demo.exe
.\network_demo.exe

# 2. Run with Custom Patient Biomarkers (e.g. Glucose=50, BP=30, Chol=20, BMI=35)
.\network_demo.exe 50 30 20 35

# 3. Run the Integrated Library Test Suite (All 3 Worklets)
g++ -std=c++14 -I include tests/test_unified_library.cpp -o test_unified.exe
.\test_unified.exe

# 4. Run the Full Linear Algebra Showcase (Worklet 1, 2, 3 Pipeline)
g++ -std=c++14 -I include examples/showcase_library_usage.cpp -o showcase.exe
.\showcase.exe
```

---

## 8. Expected Viva Questions & Model Answers

### Q1: Why use finite fields $\mathbb{F}_p$ instead of standard floating-point numbers (`float`/`double`)?
> **Answer:** Floating-point numbers cannot provide information-theoretic security. In floating point, rounding errors accumulate, and modular arithmetic does not form a mathematical field (division is not exact, and the space is infinite). Finite fields $\mathbb{F}_p$ provide exact closure under addition, multiplication, and inversion without precision loss or numerical overflow. Furthermore, uniform sampling in $\mathbb{F}_p$ creates a true discrete uniform distribution, which is mathematically required for Shannon's Perfect Secrecy (One-Time Pad).

### Q2: How does the multiplicative inverse work over $\mathbb{F}_p$? Why does it require $p$ to be prime?
> **Answer:** Multiplicative inverse $a^{-1} \pmod p$ satisfies $a \cdot a^{-1} \equiv 1 \pmod p$. By Bézout's identity, there exist integers $x, y$ such that $a \cdot x + p \cdot y = \gcd(a, p)$. Since $p$ is prime and $a \ne 0$, $\gcd(a, p) = 1$. Reducing modulo $p$ gives $a \cdot x \equiv 1 \pmod p$, meaning $x \pmod p$ is the inverse, computed in $O(\log p)$ steps by the Extended Euclidean Algorithm. If $p$ were composite (e.g. 6), non-zero elements like 2 have no inverse because $2 \cdot x \pmod 6$ can never equal 1.

### Q3: Why does secure addition require zero communication between parties?
> **Answer:** Because additive secret sharing is inherently linear. If $A = \sum a_i \pmod p$ and $B = \sum b_i \pmod p$, then $A + B = \sum (a_i + b_i) \pmod p$. Each party $i$ adds their own local shares $a_i + b_i$ without needing any data from other parties.

### Q4: If an attacker intercepts one share of a vector on the network, what can they determine about the secret?
> **Answer:** Strictly nothing (0 bits). Because the first $n-1$ shares are generated from an ideal uniform random distribution $U(0, p-1)$, any single share is statistically independent of the secret $S$. Knowing the share leaves every value in $\mathbb{F}_p$ equally likely as the true secret ($P(S=s \mid \text{share}) = 1/p$).

### Q5: What is the difference between Semi-Honest (Passive) and Malicious (Active) adversary models?
> **Answer:** 
> - In the **Semi-Honest (Honest-but-curious)** model, parties follow the protocol steps correctly but try to inspect their received shares to deduce private inputs. Additive secret sharing fully protects against semi-honest adversaries.
> - In the **Malicious (Active)** model, an adversary can actively tamper with shares ($x_i' = x_i + \Delta$) or send false intermediate values. Protecting against malicious adversaries requires information-theoretic MACs, Verifiable Secret Sharing (VSS), or the LASC verification engine.

# LASC Web Demonstration Platform
## Cross-Bank Privacy-Preserving Fraud-Risk Analysis

This folder contains the complete, production-grade web demonstration platform for the **Linear Algebra Library for Secure Computation (LASC)** as specified in `LASC_Web_Demo_Project_Specification.txt` and styled strictly according to `DESIGN-bmw.md`.

---

## 1. Architecture Overview

```
                        +---------------------------------------------+
                        |  React Frontend (Vite)                      |
                        |  - Modern Vanilla CSS (DESIGN-bmw.md)       |
                        |  - Tab 1: Bank A | Tab 2: Bank B | Tab 3: C |
                        +----------------------+----------------------+
                                               |
                                     HTTP / JSON REST (8080)
                                               |
                        +----------------------v----------------------+
                        |  C++17 REST API Server                      |
                        |  - In-memory thread-safe session store      |
                        |  - Authoritative CSV/JSON batch validator   |
                        |  - Feature engineering pipeline             |
                        |  - Zero-knowledge participant isolation     |
                        +----------------------+----------------------+
                                               |
                        +----------------------v----------------------+
                        |  LASC Adapter Layer (lasc_service.cpp)      |
                        |  Calls real LASC algorithms                 |
                        +----------------------+----------------------+
                                               |
                        +----------------------v----------------------+
                        |  LASC Core C++17 Library (lasc/lasc.hpp)    |
                        |  - Additive Secret Sharing (GF(97))         |
                        |  - Beaver Multiplication Triples            |
                        |  - Private Inner Product <x, w>             |
                        |  - LASC Verifier Component                  |
                        +---------------------------------------------+
```

---

## 2. Quick Start

### Option A: One-Command Launch
```bash
./demo/run_demo.sh
```
This runs the automated C++ test suite, starts the backend on `http://127.0.0.1:8080`, and launches the Vite React frontend on `http://localhost:3000`.

### Option B: Manual Execution
#### 1. Build and Run Backend
```bash
cd demo/backend
mkdir -p build && cd build
cmake ..
make -j4

# Run test suite
./lasc_demo_tests

# Run server
./lasc_demo_backend --port 8080 --host 0.0.0.0
```

#### 2. Run React Frontend
```bash
cd demo/frontend
npm install
npm run dev
```
Open [http://localhost:3000](http://localhost:3000) in your browser.

---

## 3. Multi-Bank Jury Demonstration (Multi-Tab Workflow)

1. **Tab 1 (Bank A - Coordinator):**
   - Click **"Create Demo Session"**
   - Select 3 participants, computation `private_inner_product`, modulus `GF(97)`
   - Bank A receives an unpredictable 6-character Join Code (e.g. `7X9K2P`) and a copyable join link.
   - Enter the synthetic transaction record:
     - Amount: `24,000`
     - Usual Amount: `2,000`
     - Transactions in Last Hour: `8`
     - New Recipient: `Yes`
   - Observe deterministic feature extraction: `x = [10, 8, 1]`
   - Click **"Submit Private Input"**

2. **Tab 2 (Bank B - Co-Party):**
   - Open [http://localhost:3000](http://localhost:3000) in a separate browser tab or window (or paste the join link)
   - Enter the Join Code and choose **Bank B**
   - Submit private weight vector `w = [2, 3, 5]`
   - Click **"Submit Private Input"**

3. **Tab 3 (Bank C - SMPC Compute Participant):**
   - Open a third browser tab, enter the Join Code, and join as **Bank C**
   - Notice all 3 banks update to `Connected` in real-time.

4. **Trigger Secure Computation:**
   - On Bank A's workspace, the **"Run Secure Computation on C++ Core"** button lights up.
   - Click it to execute additive secret sharing across the 3 parties and compute the Beaver-triple inner product.
   - View output:
     - **Reconstructed Secure Output:** `49`
     - **Plaintext Expected Baseline:** `49`
     - **LASC Verifier:** `100% Mathematical Proof Match`
     - **Risk Decision:** `ELEVATED RISK` (score 49 >= illustrative threshold 35).

---

## 4. Batch Uploads (CSV & JSON)

- Switch to the **Batch Uploads** tab in the navigation bar.
- Click **"Download Sample CSV"** or **"Edge Cases (Validation Test)"**.
- Drag and drop or upload the file.
- The C++ backend authoritative validator parses rows, rejects negative amounts or zero usual amounts with row-specific diagnostic reports, and encodes valid records into $GF(97)^3$.
- Click **"Confirm & Run Secure Batch Computation"** to execute multi-record Beaver triple inner products against the model weights.

---

## 5. Live Negative Test (Jury Discrepancy Verification)

- Switch to the **Jury Rehearsal** tab in the top navigation.
- Click **"Execute Live Negative Test"**.
- The frontend invokes the backend endpoint `GET /api/v1/test/verifier-mismatch`, which deliberately corrupts the expected baseline ($90$ vs $49$) and tests `lasc::Verifier<97>::verify(49, 90)`.
- The verifier intercepts the discrepancy and returns `mismatch_detected_by_verifier: true`.

---

## 6. Design System Compliance (`DESIGN-bmw.md`)

- **Palette:** Light canvas `#ffffff`, dark navy hero bands `#1a2129`, BMW Corporate Blue `#1c69d4`, soft cards `#fafafa`, hairlines `#e6e6e6`.
- **Typography:** Inter font family pairing high-contrast 700 bold display with 300 Light body paragraphs.
- **Corner Radii:** Rectangular `0px` border-radius across all buttons, cards, text inputs, and tables.
- **Accents:** Signature 4px horizontal M Tricolor stripe (`#0066b1` → `#1c69d4` → `#e22718`) divider.
- **Depth:** No drop shadows; contrast established cleanly via color blocking and 1px hairlines.

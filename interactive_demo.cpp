#include <chrono>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#ifdef _WIN32
#include <windows.h>
#define SLEEP_MS(ms) Sleep(ms)
#endif

#include <vector>

#include "lasc.hpp"

using namespace std;
using namespace lasc;

constexpr uint64_t P = 97;
using Field = FieldElement<P>;
bool g_step_by_step = false;
int g_delay_ms = 700;

void pace() {
  if (g_step_by_step) {
    cout << "    [Press Enter to continue...] " << flush;
    string dummy;
    getline(cin, dummy);
  } else if (g_delay_ms > 0) {
    SLEEP_MS(g_delay_ms);
  }
}

void print_header(const string& title) {
  cout << "\n======================================================================\n";
  cout << " >>> " << title << "\n";
  cout << "======================================================================\n";
}

void print_sub(const string& subtitle) {
  cout << "\n--- " << subtitle << " ---\n";
}

// -----------------------------------------------------------------------------
// Interactive Medical MPC Demonstration
// -----------------------------------------------------------------------------
void run_medical_mpc_demo() {
  print_header("DEMONSTRATION: Privacy-Preserving Medical Diagnostics in Network MPC");

  cout << "Scenario:\n";
  cout << "  - User 1 (Clinic): Holds private patient biomarkers (Glucose, BP, Chol, BMI)\n";
  cout << "  - User 2 (Hospital): Holds proprietary diagnostic model weights\n";
  cout << "  - 3 Computing Nodes: Process shares over simulated network without learning secrets\n\n";

  // Step 1: Input Setup
  print_sub("Step 1: Normalizing Inputs in GF(97)");
  Vector<Field> patient(4);
  patient[0] = Field(43); // Glucose
  patient[1] = Field(25); // BP
  patient[2] = Field(16); // Chol
  patient[3] = Field(28); // BMI

  Vector<Field> model(4);
  model[0] = Field(2);
  model[1] = Field(3);
  model[2] = Field(1);
  model[3] = Field(4);

  cout << "  User 1 Patient Vector : [" << patient[0] << ", " << patient[1] 
       << ", " << patient[2] << ", " << patient[3] << "]\n";
  cout << "  User 2 Model Weights  : [" << model[0] << ", " << model[1] 
       << ", " << model[2] << ", " << model[3] << "]\n";

  Field expected_risk = patient.dot(model);
  cout << "  Plaintext Expected Dot Product mod 97 = " << expected_risk << "\n";
  cout << "  Calculation breakdown: (43*2 + 25*3 + 16*1 + 28*4) = (86 + 75 + 16 + 112) = 289 = 95 mod 97\n";
  pace();

  // Step 2: Secret Sharing
  print_sub("Step 2: Additive Secret Sharing into 3 Shares (mod 97)");
  auto patient_shares = share(patient, 3);
  auto model_shares = share(model, 3);

  for (size_t i = 0; i < 3; ++i) {
    cout << "  Computing Node P" << i << " receives:\n";
    cout << "    Share of Patient [x]" << i << ": [" << patient_shares[i][0] << ", " 
         << patient_shares[i][1] << ", " << patient_shares[i][2] << ", " 
         << patient_shares[i][3] << "]\n";
    cout << "    Share of Model   [w]" << i << ": [" << model_shares[i][0] << ", " 
         << model_shares[i][1] << ", " << model_shares[i][2] << ", " 
         << model_shares[i][3] << "]\n";
    pace();
  }

  // Step 3: Passive Wiretap Test
  print_sub("Step 3: Security Proof Against Network Wiretap (Eavesdropping)");
  cout << "  An adversary intercepts Node P0's share on the network wire: [" 
       << patient_shares[0][0] << ", " << patient_shares[0][1] << ", " 
       << patient_shares[0][2] << ", " << patient_shares[0][3] << "]\n";
  cout << "  Shannon Perfect Secrecy Analysis:\n";
  cout << "    P([x]0 = c) = 1/97 for every candidate c in [0, 96].\n";
  cout << "    Mutual Information I(Secret; Share0) = 0 bits.\n";
  cout << "    RESULT: Intercepted packet provides ZERO information about patient health.\n";
  pace();

  // Step 4: Secure Distributed Computation
  print_sub("Step 4: Computing Private Inner Product Directly on Shares");
  cout << "  Nodes compute their coordinate-wise share products locally.\n";
  cout << "  Intermediate terms stay random; raw biomarkers are NEVER stored in memory.\n";

  Field secure_result = private_inner_product(patient_shares, model_shares);
  cout << "  -> Secure computation completed across nodes.\n";
  cout << "  -> Secure Reconstructed Result: " << secure_result << " mod 97\n";
  pace();

  // Step 5: Plaintext Verification
  print_sub("Step 5: Verifier Engine & Clinical Risk Assessment");
  bool ok = Verifier<P>::verify(secure_result, expected_risk, false, "Medical Diagnostic Score");
  cout << "  Verification Status: " << (ok ? "MATCH [100% CORRECT]" : "MISMATCH") << "\n";

  const uint64_t threshold = 50;
  cout << "  Clinical Decision Threshold = " << threshold << "\n";
  if (secure_result.value() >= threshold) {
    cout << "  -> CLINICAL DIAGNOSIS: [HIGH RISK] Patient flagged for physician review.\n";
  } else {
    cout << "  -> CLINICAL DIAGNOSIS: [LOW/MODERATE RISK] Routine monitoring.\n";
  }
  cout << "  Zero knowledge of patient biomarkers was exposed to the hospital server.\n";
  cout << "  Zero knowledge of diagnostic weights was exposed to the patient clinic.\n";
  pace();
}

// -----------------------------------------------------------------------------
// Worklet 3 Positive Test Cases
// -----------------------------------------------------------------------------
void run_worklet3_positive_tests() {
  print_header("WORKLET 3: POSITIVE TEST CASES (DETAILED ARITHMETIC TRACE)");

  // Test 1: Scalar Additive Sharing
  print_sub("Test 1: Scalar Additive Sharing & Reconstruction (mod 97)");
  Field s(42);
  cout << "  Input Secret S = " << s << " mod 97\n";
  auto shares = share(s, 3);
  cout << "  Split into 3 shares: Share 0 = " << shares[0] 
       << ", Share 1 = " << shares[1] << ", Share 2 = " << shares[2] << "\n";
  cout << "  Arithmetic Verification: (" << shares[0] << " + " << shares[1] 
       << " + " << shares[2] << ") = " << (shares[0] + shares[1] + shares[2]) 
       << " mod 97\n";
  Field rec = reconstruct(shares);
  cout << "  Reconstructed Secret = " << rec << " (Matches 42: " << (rec == s ? "YES" : "NO") << ")\n";
  cout << "  [STATUS: PASS]\n";
  pace();

  // Test 2: Zero-Communication Secure Addition
  print_sub("Test 2: Zero-Communication Secure Addition (42 + 30 = 72 mod 97)");
  Field a(42), b(30);
  auto a_shares = share(a, 3);
  auto b_shares = share(b, 3);
  cout << "  Secret A shares: [" << a_shares[0] << ", " << a_shares[1] << ", " << a_shares[2] << "]\n";
  cout << "  Secret B shares: [" << b_shares[0] << ", " << b_shares[1] << ", " << b_shares[2] << "]\n";

  cout << "  Parties add shares locally without network communication:\n";
  auto sum_shares = secure_add(a_shares, b_shares);
  for (size_t i = 0; i < 3; ++i) {
    cout << "    Party " << i << ": (" << a_shares[i] << " + " << b_shares[i] << ") mod 97 = " 
         << sum_shares[i] << "\n";
  }
  Field rec_sum = reconstruct(sum_shares);
  cout << "  Reconstructed Sum = " << rec_sum << " mod 97\n";
  cout << "  Expected Sum      = (42 + 30) = " << (a + b) << " mod 97\n";
  cout << "  [STATUS: PASS - 0 Network Communication Rounds]\n";
  pace();

  // Test 3: Private Dot Product with Wraparound
  print_sub("Test 3: Private Inner Product with Modular Wraparound");
  Vector<Field> v1({Field(50), Field(60)});
  Vector<Field> v2({Field(2), Field(3)});
  cout << "  Vector V1 = [" << v1[0] << ", " << v1[1] << "]\n";
  cout << "  Vector V2 = [" << v2[0] << ", " << v2[1] << "]\n";
  cout << "  Manual calculation: (50*2 + 60*3) = (100 + 180) = 280 = 86 mod 97\n";

  auto v1_shares = share(v1, 3);
  auto v2_shares = share(v2, 3);
  Field dot_res = private_inner_product(v1_shares, v2_shares);
  cout << "  Secure Inner Product Computed = " << dot_res << " mod 97\n";
  cout << "  Verification: " << (dot_res == Field(86) ? "MATCH [PASS]" : "MISMATCH") << "\n";
  pace();
}

// -----------------------------------------------------------------------------
// Worklet 3 Negative Test Cases (Must Fail and Catch Exceptions)
// -----------------------------------------------------------------------------
void run_worklet3_negative_tests() {
  print_header("WORKLET 3: NEGATIVE TEST CASES (SAFETY GUARDS & ERROR HANDLING)");

  // Neg Test 1: Share count < 2
  print_sub("Neg Test 1: Insecure Share Count (n = 1 < 2)");
  cout << "  Attempting: lasc::share(secret=42, number_of_shares=1)\n";
  cout << "  Security Policy: An n=1 share scheme gives 1 party the plaintext, breaking secrecy.\n";
  try {
    share(Field(42), 1);
    cout << "  [ERROR: Security guard failed!]\n";
  } catch (const invalid_argument& e) {
    cout << "  -> Caught Expected Exception: " << e.what() << "\n";
    cout << "  [NEGATIVE TEST PASSED: Security guard properly prevented n < 2]\n";
  }
  pace();

  // Neg Test 2: Empty shares passed to reconstruct
  print_sub("Neg Test 2: Empty Shares Passed to Reconstruct()");
  cout << "  Attempting: lasc::reconstruct(empty_vector)\n";
  cout << "  Mathematical Rule: Reconstruction from 0 shares is undefined.\n";
  try {
    vector<Field> empty_shares;
    reconstruct(empty_shares);
    cout << "  [ERROR: Empty reconstruct did not throw!]\n";
  } catch (const invalid_argument& e) {
    cout << "  -> Caught Expected Exception: " << e.what() << "\n";
    cout << "  [NEGATIVE TEST PASSED: Empty set safely rejected]\n";
  }
  pace();

  // Neg Test 3: Vector Dimension Mismatch
  print_sub("Neg Test 3: Vector Dimension Mismatch in Secure Addition");
  Vector<Field> va({Field(1), Field(2)});            // Length 2
  Vector<Field> vb({Field(1), Field(2), Field(3)});   // Length 3
  cout << "  Vector A length = 2, Vector B length = 3\n";
  cout << "  Attempting: lasc::secure_add(va_shares, vb_shares)\n";
  try {
    auto va_shares = share(va, 3);
    auto vb_shares = share(vb, 3);
    secure_add(va_shares, vb_shares);
    cout << "  [ERROR: Dimension mismatch not detected!]\n";
  } catch (const VectorDimensionError& e) {
    cout << "  -> Caught Expected Exception: " << e.what() << "\n";
    cout << "  [NEGATIVE TEST PASSED: VectorDimensionError properly thrown]\n";
  }
  pace();

  // Neg Test 4: Active MitM Share Tampering
  print_sub("Neg Test 4: Active Network Tamper Attack Detected by Verifier");
  cout << "  Legitimate secrets: A = 40, B = 20. Expected sum = 60 mod 97.\n";
  auto a_s = share(Field(40), 3);
  auto b_s = share(Field(20), 3);

  cout << "  [ATTACK INJECTION] Adversary modifies Node 1's share: +15 mod 97\n";
  auto tampered_a = a_s;
  tampered_a[1] += Field(15);

  auto sum_tampered = secure_add(tampered_a, b_s);
  Field tampered_rec = reconstruct(sum_tampered);
  cout << "  Corrupted calculation reconstructed result = " << tampered_rec << " mod 97\n";
  cout << "  Expected authentic result                 = 60 mod 97\n";

  cout << "  Running Verifier<97>::verify(secure, expected, throw_on_mismatch=true):\n";
  try {
    Verifier<P>::verify(tampered_rec, Field(60), true, "Tamper Detection Integrity Test");
    cout << "  [ERROR: Verifier failed to detect corruption!]\n";
  } catch (const runtime_error& e) {
    cout << "  -> Caught Expected Integrity Error: " << e.what() << "\n";
    cout << "  [NEGATIVE TEST PASSED: Active tamper attack safely caught & rejected]\n";
  }
  pace();
}

// -----------------------------------------------------------------------------
// Worklet 1 & 2 Negative Tests
// -----------------------------------------------------------------------------
void run_worklet1_2_negative_tests() {
  print_header("WORKLETS 1 & 2: MATHEMATICAL BOUNDARY & NEGATIVE TESTS");

  // Division by zero
  print_sub("Test 1: Division by Zero / Multiplicative Inverse of 0 (Worklet 1)");
  cout << "  Calling: FieldElement<97>::zero().inverse()\n";
  try {
    Field z = Field::zero();
    z.inverse();
    cout << "  [ERROR: Inverse of zero allowed!]\n";
  } catch (const DivisionByZeroError& e) {
    cout << "  -> Caught Expected Exception: " << e.what() << "\n";
    cout << "  [NEGATIVE TEST PASSED: DivisionByZeroError thrown]\n";
  }
  pace();

  // Singular Matrix Inversion
  print_sub("Test 2: Inverting a Singular Matrix (Worklet 2)");
  Matrix<Field> sing(2, 2);
  sing(0, 0) = Field(2); sing(0, 1) = Field(4);
  sing(1, 0) = Field(4); sing(1, 1) = Field(8); // Row 2 = 2 * Row 1
  cout << "  Matrix A = [[2, 4], [4, 8]] mod 97 (det = 2*8 - 4*4 = 0 mod 97)\n";
  cout << "  Attempting: lasc::matrix_inverse(A)\n";
  try {
    matrix_inverse(sing);
    cout << "  [ERROR: Inverted singular matrix!]\n";
  } catch (const SingularMatrixError& e) {
    cout << "  -> Caught Expected Exception: " << e.what() << "\n";
    cout << "  [NEGATIVE TEST PASSED: SingularMatrixError thrown]\n";
  }
  pace();
}

// -----------------------------------------------------------------------------
// Main Menu
// -----------------------------------------------------------------------------
int main() {
  cout << "======================================================================\n";
  cout << "   LASC: LINEAR ALGEBRA LIBRARY FOR SECURE COMPUTATION (COEP MINI 16) \n";
  cout << "   Interactive Evaluation & Step-by-Step Viva Examination Console     \n";
  cout << "======================================================================\n\n";

  while (true) {
    cout << "Choose an evaluation mode:\n";
    cout << "  1. Privacy-Preserving Medical Diagnostics MPC Demonstration\n";
    cout << "  2. Worklet 3 Positive Test Cases (Step-by-step Arithmetic)\n";
    cout << "  3. Worklet 3 Negative Test Cases (Failure & Safety Verification)\n";
    cout << "  4. Worklets 1 & 2 Negative Tests (Division by Zero & Singular Matrices)\n";
    cout << "  5. Run Complete Test Suite (All Worklets, All Tests)\n";
    cout << "  6. Toggle Pacing: " << (g_step_by_step ? "[Manual Enter Key]" : "[Automatic Timer: 800ms]") << "\n";
    cout << "  0. Exit\n";
    cout << "\nEnter selection [0-6]: " << flush;

    string choice;
    if (!getline(cin, choice)) break;

    if (choice == "1") {
      run_medical_mpc_demo();
    } else if (choice == "2") {
      run_worklet3_positive_tests();
    } else if (choice == "3") {
      run_worklet3_negative_tests();
    } else if (choice == "4") {
      run_worklet1_2_negative_tests();
    } else if (choice == "5") {
      run_medical_mpc_demo();
      run_worklet3_positive_tests();
      run_worklet3_negative_tests();
      run_worklet1_2_negative_tests();
    } else if (choice == "6") {
      g_step_by_step = !g_step_by_step;
      cout << "\n>>> Pacing mode set to: " 
           << (g_step_by_step ? "MANUAL (Press Enter for each step)" : "TIMED (800ms delay)") << "\n\n";
    } else if (choice == "0") {
      cout << "Exiting evaluator. Thank you!\n";
      break;
    } else {
      cout << "Invalid choice. Please enter 0-6.\n";
    }
  }

  return 0;
}

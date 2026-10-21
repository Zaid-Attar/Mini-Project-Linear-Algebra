#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

#ifdef _WIN32
#include <windows.h>
#define SLEEP_MS(ms) Sleep(ms)
#else
#include <unistd.h>
#define SLEEP_MS(ms) usleep((ms) * 1000)
#endif

#include "lasc.hpp"

using namespace std;
using namespace lasc;

constexpr uint64_t P = 97;
using Field = FieldElement<P>;

void pace(int ms = 700) {
  SLEEP_MS(ms);
}

void print_banner() {
  cout << "\n======================================================================\n";
  cout << "       WORKLET 3: SECURE MULTI-PARTY COMPUTATION DEMONSTRATOR         \n";
  cout << "======================================================================\n";
  cout << "  Core Modules: Additive Secret Sharing, Secure Addition,             \n";
  cout << "                Private Inner Product, Private Matrix Multiplication, \n";
  cout << "                and Plaintext Verification Engine.                    \n";
  cout << "  Finite Field: GF(" << P << ")\n";
  cout << "======================================================================\n\n";
}

// 1. Custom User Input Interactive Secret Sharing
void demo_custom_secret_sharing() {
  cout << "\n--- 1. Interactive Scalar Secret Sharing & Reconstruction ---\n";
  int user_val, num_parties;
  cout << "Enter a secret integer (0 to 96): ";
  if (!(cin >> user_val)) return;
  cout << "Enter number of computing parties / shares (>= 2): ";
  if (!(cin >> num_parties)) return;

  Field secret(user_val);
  cout << "\n[Step 1] Normalizing secret in GF(" << P << "): S = " << secret << "\n";
  pace();

  try {
    cout << "[Step 2] Generating " << num_parties << " additive secret shares...\n";
    auto shares = share(secret, static_cast<size_t>(num_parties));

    for (size_t i = 0; i < shares.size(); ++i) {
      cout << "    Party " << i << " holds share: " << shares[i] << "\n";
      pace(300);
    }

    cout << "\n[Step 3] Reconstructing secret: S = sum(shares) mod " << P << "...\n";
    pace();
    Field rec = reconstruct(shares);
    cout << "  -> Reconstructed Secret: " << rec << "\n";

    bool match = (rec == secret);
    cout << "  -> Verification: " << (match ? "[PASS - Exact Match]" : "[FAIL]") << "\n";
  } catch (const exception& e) {
    cout << "  -> Caught Exception: " << e.what() << "\n";
  }
}

// 2. Custom User Input Interactive Vector Inner Product
void demo_custom_inner_product() {
  cout << "\n--- 2. Interactive 2-Party Private Inner Product <X, Y> ---\n";
  int x1, x2, y1, y2;
  cout << "User 1 (Client): Enter 2 numbers for Vector X (space-separated): ";
  if (!(cin >> x1 >> x2)) return;
  cout << "User 2 (Server): Enter 2 numbers for Vector Y (space-separated): ";
  if (!(cin >> y1 >> y2)) return;

  Vector<Field> X(2), Y(2);
  X[0] = Field(x1); X[1] = Field(x2);
  Y[0] = Field(y1); Y[1] = Field(y2);

  cout << "\n[Step 1] Inputs over GF(" << P << "):\n";
  cout << "  Vector X = [" << X[0] << ", " << X[1] << "]\n";
  cout << "  Vector Y = [" << Y[0] << ", " << Y[1] << "]\n";

  Field expected = (X[0] * Y[0]) + (X[1] * Y[1]);
  cout << "  Theoretical Plaintext Dot Product = (" 
       << X[0] << "*" << Y[0] << " + " << X[1] << "*" << Y[1] << ") mod " << P 
       << " = " << expected << "\n";
  pace();

  cout << "\n[Step 2] Splitting X and Y into 3 additive secret shares across nodes...\n";
  auto x_shares = share(X, 3);
  auto y_shares = share(Y, 3);

  for (size_t i = 0; i < 3; ++i) {
    cout << "  Node " << i << " holds:\n";
    cout << "    [x]_" << i << " = [" << x_shares[i][0] << ", " << x_shares[i][1] << "]\n";
    cout << "    [y]_" << i << " = [" << y_shares[i][0] << ", " << y_shares[i][1] << "]\n";
    pace(300);
  }

  cout << "\n[Step 3] Computing Private Inner Product directly on shares...\n";
  pace();
  Field secure_res = private_inner_product(x_shares, y_shares);

  cout << "  -> Secure Reconstructed Result: " << secure_res << "\n";
  cout << "  -> Ground Truth Plaintext     : " << expected << "\n";

  bool ok = Verifier<P>::verify(secure_res, expected, false, "Worklet 3 Inner Product");
  cout << "  -> Verifier Engine Status     : " << (ok ? "MATCH [100% CORRECT]" : "MISMATCH") << "\n";
}

// 3. Worklet 3 Positive & Negative Test Cases
void run_worklet3_test_cases() {
  cout << "\n--- 3. Worklet 3 Automated Positive & Negative Test Suite ---\n";

  cout << "\n[TEST CASE 1: Zero-Communication Secure Addition (Positive)]\n";
  Field a(42), b(30);
  auto a_s = share(a, 3);
  auto b_s = share(b, 3);
  auto sum_s = secure_add(a_s, b_s);
  Field rec_sum = reconstruct(sum_s);
  cout << "  42 + 30 mod 97 = " << rec_sum << " (Expected: 72) -> " 
       << (rec_sum == Field(72) ? "PASS" : "FAIL") << "\n";
  pace();

  cout << "\n[TEST CASE 2: Negative - Insecure Party Count (n = 1)]\n";
  cout << "  Attempting to share with n = 1 party (violates security threshold)...\n";
  try {
    share(Field(42), 1);
    cout << "  ERROR: Exception not thrown!\n";
  } catch (const invalid_argument& e) {
    cout << "  -> Expected Exception Caught: " << e.what() << "\n";
    cout << "  [NEGATIVE TEST PASSED: Security guard enforced n >= 2]\n";
  }
  pace();

  cout << "\n[TEST CASE 3: Negative - Vector Dimension Mismatch]\n";
  Vector<Field> va({Field(1), Field(2)});
  Vector<Field> vb({Field(1), Field(2), Field(3)});
  cout << "  Attempting to add Vector of length 2 and Vector of length 3...\n";
  try {
    auto va_s = share(va, 3);
    auto vb_s = share(vb, 3);
    secure_add(va_s, vb_s);
    cout << "  ERROR: Dimension mismatch not detected!\n";
  } catch (const VectorDimensionError& e) {
    cout << "  -> Expected Exception Caught: " << e.what() << "\n";
    cout << "  [NEGATIVE TEST PASSED: VectorDimensionError safely thrown]\n";
  }
  pace();

  cout << "\n[TEST CASE 4: Negative - Active Share Tampering Detection]\n";
  cout << "  Simulating Man-in-the-Middle adding +10 mod 97 to Party 1 share...\n";
  auto tampered_a_s = a_s;
  tampered_a_s[1] += Field(10);
  auto tampered_sum_s = secure_add(tampered_a_s, b_s);
  Field tampered_res = reconstruct(tampered_sum_s);
  cout << "  Tampered result = " << tampered_res << " (Expected original: 72)\n";
  bool verify_status = Verifier<P>::verify(tampered_res, Field(72), false, "Tamper Resistance Test");
  if (!verify_status) {
    cout << "  [NEGATIVE TEST PASSED: Verifier successfully detected corrupted share!]\n";
  }
  pace();
}

int main() {
  print_banner();

  while (true) {
    cout << "Select Worklet 3 Action:\n";
    cout << "  1. Custom Secret Sharing & Reconstruction (Enter your own number)\n";
    cout << "  2. Custom 2-Party Private Inner Product (Enter User 1 & User 2 vectors)\n";
    cout << "  3. Run Worklet 3 Positive & Negative Test Suite\n";
    cout << "  0. Exit\n";
    cout << "Enter choice [0-3]: ";

    int choice;
    if (!(cin >> choice)) break;

    if (choice == 1) {
      demo_custom_secret_sharing();
    } else if (choice == 2) {
      demo_custom_inner_product();
    } else if (choice == 3) {
      run_worklet3_test_cases();
    } else if (choice == 0) {
      cout << "Exiting Worklet 3 demonstrator.\n";
      break;
    } else {
      cout << "Invalid choice.\n";
    }
    cout << "\n----------------------------------------------------------------------\n";
  }

  return 0;
}

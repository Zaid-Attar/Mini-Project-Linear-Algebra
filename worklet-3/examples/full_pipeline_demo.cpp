#include <iostream>
#include <iomanip>

#include "lasc.hpp"

// ============================================================================
// End-to-End Pipeline Demonstration
// Unifying Worklet 1, Worklet 2, and Worklet 3 into a single cohesive flow:
//   Input Matrix / Vector ->
//   Finite Field Algebra (W1) ->
//   Linear System Solution Ax = b (W2) ->
//   Additive Secret Sharing (W3) ->
//   Secure Addition & Beaver Private Inner Product (W3) ->
//   Plaintext Verification (W3)
// ============================================================================

int main() {
  using Field = lasc::FieldElement<97>;

  std::cout << "===============================================================\n";
  std::cout << "      LASC: LINEAR ALGEBRA LIBRARY FOR SECURE COMPUTATION      \n";
  std::cout << "            Full 3-Worklet Integrated Pipeline Demo           \n";
  std::cout << "===============================================================\n\n";

  // --------------------------------------------------------------------------
  // Phase 1: Worklet 1 - Data Structures over Finite Field GF(97)
  // --------------------------------------------------------------------------
  std::cout << "[Worklet 1] Setting up Matrix A and Vector b over GF(97)...\n";
  lasc::Matrix<Field> A(2, 2);
  A(0, 0) = Field(3); A(0, 1) = Field(1);
  A(1, 0) = Field(1); A(1, 1) = Field(2);

  lasc::Vector<Field> b(2);
  b[0] = Field(9);
  b[1] = Field(8);

  std::cout << "  Matrix A:\n";
  std::cout << "    [" << A(0, 0) << ", " << A(0, 1) << "]\n";
  std::cout << "    [" << A(1, 0) << ", " << A(1, 1) << "]\n";
  std::cout << "  Vector b: [" << b[0] << ", " << b[1] << "]\n\n";

  // --------------------------------------------------------------------------
  // Phase 2: Worklet 2 - Linear Algebra Operations over GF(97)
  // --------------------------------------------------------------------------
  std::cout << "[Worklet 2] Computing Determinant, Rank, and Solving Ax = b...\n";
  Field detA = lasc::determinant(A);
  std::size_t rankA = lasc::rank(A);
  std::cout << "  det(A) = " << detA << " (mod 97)\n";
  std::cout << "  rank(A) = " << rankA << "\n";

  lasc::Vector<Field> x = lasc::solve(A, b);
  std::cout << "  Solution Vector x: [" << x[0] << ", " << x[1] << "]\n";

  // Verify Ax = b in plaintext
  lasc::Vector<Field> check_b(2);
  check_b[0] = (A(0, 0) * x[0]) + (A(0, 1) * x[1]);
  check_b[1] = (A(1, 0) * x[0]) + (A(1, 1) * x[1]);
  assert(lasc::verify(check_b, b, true, "Worklet 2 Plaintext Ax = b check"));
  std::cout << "  Plaintext Ax == b check: MATCH\n\n";

  // --------------------------------------------------------------------------
  // Phase 3: Worklet 3 - Secure Computation on Solution Vector x
  // --------------------------------------------------------------------------
  std::cout << "[Worklet 3] Entering Secure Computation Domain...\n";
  const std::size_t n_parties = 3;

  // Step 3.1: Additive secret sharing of vector x across 3 parties
  std::cout << "  3.1 Secret sharing vector x across " << n_parties << " parties:\n";
  auto x_shares = lasc::share(x, n_parties);
  for (std::size_t i = 0; i < n_parties; ++i) {
    std::cout << "      Party " << i << " share of x: ["
              << x_shares[i][0] << ", " << x_shares[i][1] << "]\n";
  }

  // Step 3.2: Secret sharing of a query vector q = [2, 5]
  lasc::Vector<Field> q(2);
  q[0] = Field(2); q[1] = Field(5);
  std::cout << "  3.2 Secret sharing query vector q = [2, 5] across " << n_parties << " parties:\n";
  auto q_shares = lasc::share(q, n_parties);

  // Step 3.3: Secure share-wise addition (x + q) without reconstruction
  std::cout << "  3.3 Performing local secure addition: shares(x) + shares(q)...\n";
  auto sum_shares = lasc::secure_add(x_shares, q_shares);
  auto sum_reconstructed = lasc::reconstruct(sum_shares);
  lasc::Vector<Field> plain_sum(2);
  plain_sum[0] = x[0] + q[0];
  plain_sum[1] = x[1] + q[1];
  assert(lasc::verify(sum_reconstructed, plain_sum, true, "Secure Addition Check"));
  std::cout << "      Reconstructed sum: [" << sum_reconstructed[0]
            << ", " << sum_reconstructed[1] << "] (Matches plaintext x + q)\n";

  // Step 3.4: Beaver-triple based private inner product <x, q>
  std::cout << "  3.4 Computing Beaver-triple Private Inner Product <x, q>...\n";
  Field secure_dot = lasc::private_inner_product(x_shares, q_shares);
  Field plain_dot = (x[0] * q[0]) + (x[1] * q[1]);

  std::cout << "      Secure Inner Product Result: " << secure_dot << "\n";
  std::cout << "      Plaintext Expected Result:   " << plain_dot << "\n";
  assert(lasc::verify(secure_dot, plain_dot, true, "Private Inner Product Check"));
  std::cout << "      Verification Engine: MATCH [SUCCESS]\n\n";

  std::cout << "===============================================================\n";
  std::cout << "   FULL PIPELINE TEST PASSED: ALL 3 WORKLETS INTEGRATED!       \n";
  std::cout << "===============================================================\n";

  return 0;
}

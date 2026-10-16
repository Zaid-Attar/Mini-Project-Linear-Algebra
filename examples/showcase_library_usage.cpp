#include <iostream>
#include <vector>

// Single include that brings in all 3 worklets:
// - Worklet 1: FieldElement, Vector, Matrix
// - Worklet 2: Gaussian Elimination, Rank, Determinant, Inverse, Solve
// - Worklet 3: Secret Sharing, Secure Addition, Beaver Triples, Private Inner Product, Verifier
#include "lasc.hpp"

int main() {
  // Define our finite prime field: GF(97)
  constexpr std::uint64_t P = 97;
  using Field = lasc::FieldElement<P>;

  std::cout << "====================================================================\n";
  std::cout << "     SHOWCASE: LINEAR ALGEBRA LIBRARY FOR SECURE COMPUTATION        \n";
  std::cout << "====================================================================\n\n";

  // -------------------------------------------------------------------------------
  // 1. WORKLET 1: Exact Field Arithmetic & Vector/Matrix Construction
  // -------------------------------------------------------------------------------
  std::cout << "--- 1. Worklet 1: Exact Finite Field Arithmetic & Linear Algebra Types ---\n";

  // Matrix A (2x2) and Vector b (length 2)
  lasc::Matrix<Field> A(2, 2);
  A(0, 0) = Field(3); A(0, 1) = Field(1);
  A(1, 0) = Field(1); A(1, 1) = Field(2);

  lasc::Vector<Field> b(2);
  b[0] = Field(9);
  b[1] = Field(8);

  std::cout << "  Matrix A:\n";
  std::cout << "    [" << A(0, 0) << ", " << A(0, 1) << "]\n";
  std::cout << "    [" << A(1, 0) << ", " << A(1, 1) << "]\n";
  std::cout << "  Vector b = [" << b[0] << ", " << b[1] << "]\n\n";

  // -------------------------------------------------------------------------------
  // 2. WORKLET 2: Linear Algebra Algorithms over GF(p)
  // -------------------------------------------------------------------------------
  std::cout << "--- 2. Worklet 2: Linear Algebra Algorithms over GF(97) ---\n";

  std::cout << "  Rank of A: " << lasc::rank(A) << '\n';
  std::cout << "  Determinant of A: " << lasc::determinant(A) << '\n';

  // Solve Ax = b
  lasc::Vector<Field> x = lasc::solve(A, b);
  std::cout << "  Solution to Ax = b: x = [" << x[0] << ", " << x[1] << "]\n\n";

  // -------------------------------------------------------------------------------
  // 3. WORKLET 3: Additive Secret Sharing & Secure Computation
  // -------------------------------------------------------------------------------
  std::cout << "--- 3. Worklet 3: Privacy-Preserving Secure Computation Primitives ---\n";

  const std::size_t num_parties = 3;
  std::cout << "  [Step A] Splitting solution vector x into " << num_parties
            << " additive secret shares:\n";

  // Each party gets a share vector; individual shares look like random noise
  auto x_shares = lasc::SCEngine<P>::share(x, num_parties);
  for (std::size_t i = 0; i < num_parties; ++i) {
    std::cout << "    Party " << i << " holds share: ["
              << x_shares[i][0] << ", " << x_shares[i][1] << "]\n";
  }

  // Query vector y (e.g. sensitive query from a client)
  lasc::Vector<Field> y(2);
  y[0] = Field(5);
  y[1] = Field(4);
  auto y_shares = lasc::SCEngine<P>::share(y, num_parties);

  std::cout << "\n  [Step B] Performing Share-Wise Secure Addition (x + y):\n";
  // Zero communication rounds needed - each party adds locally
  auto sum_shares = lasc::SCEngine<P>::secure_add(x_shares, y_shares);
  auto reconstructed_sum = lasc::SCEngine<P>::reconstruct(sum_shares);

  std::cout << "    Reconstructed sum = [" << reconstructed_sum[0]
            << ", " << reconstructed_sum[1] << "]\n";

  std::cout << "\n  [Step C] Performing Beaver-Triple Private Inner Product <x, y>:\n";
  // Computes inner product directly on shares; reveals ONLY the final scalar
  Field secure_dot = lasc::SCEngine<P>::private_inner_product(x_shares, y_shares);
  std::cout << "    Secure Inner Product Result = " << secure_dot << '\n';

  // -------------------------------------------------------------------------------
  // 4. VERIFICATION: Compare Secure Output with Plaintext Output
  // -------------------------------------------------------------------------------
  std::cout << "\n--- 4. Verification Engine ---\n";
  Field expected_dot = (x[0] * y[0]) + (x[1] * y[1]); // 2*5 + 3*4 = 10 + 12 = 22
  std::cout << "  Plaintext Expected = (2 * 5) + (3 * 4) = " << expected_dot << '\n';

  bool match = lasc::Verifier<P>::verify(secure_dot, expected_dot, true, "Showcase Dot Product");
  std::cout << "  Verification: " << (match ? "MATCH [100% Correct]" : "MISMATCH") << "\n\n";

  std::cout << "====================================================================\n";
  std::cout << "     DEMONSTRATION COMPLETED SUCCESSFULLY USING THE LASC LIBRARY    \n";
  std::cout << "====================================================================\n";

  return 0;
}

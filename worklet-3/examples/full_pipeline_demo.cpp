#include <cassert>
#include <iomanip>
#include <iostream>

#include "lasc.hpp"

using namespace std;
using namespace lasc;

int main() {
  using lasc::rank;
  using Field = FieldElement<97>;

  cout << "===============================================================\n";
  cout << "      LASC: LINEAR ALGEBRA LIBRARY FOR SECURE COMPUTATION      \n";
  cout << "            Full 3-Worklet Integrated Pipeline Demo           \n";
  cout << "===============================================================\n\n";

  cout << "[Worklet 1] Setting up Matrix A and Vector b over GF(97)...\n";
  Matrix<Field> A(2, 2);
  A(0, 0) = Field(3); A(0, 1) = Field(1);
  A(1, 0) = Field(1); A(1, 1) = Field(2);

  Vector<Field> b(2);
  b[0] = Field(9);
  b[1] = Field(8);

  cout << "  Matrix A:\n";
  cout << "    [" << A(0, 0) << ", " << A(0, 1) << "]\n";
  cout << "    [" << A(1, 0) << ", " << A(1, 1) << "]\n";
  cout << "  Vector b: [" << b[0] << ", " << b[1] << "]\n\n";

  cout << "[Worklet 2] Computing Determinant, Rank, and Solving Ax = b...\n";
  Field detA = determinant(A);
  size_t rankA = rank(A);
  cout << "  det(A) = " << detA << " (mod 97)\n";
  cout << "  rank(A) = " << rankA << "\n";

  Vector<Field> x = solve(A, b);
  cout << "  Solution Vector x: [" << x[0] << ", " << x[1] << "]\n";

  Vector<Field> check_b(2);
  check_b[0] = (A(0, 0) * x[0]) + (A(0, 1) * x[1]);
  check_b[1] = (A(1, 0) * x[0]) + (A(1, 1) * x[1]);
  assert(verify(check_b, b, true, "Worklet 2 Plaintext Ax = b check"));
  cout << "  Plaintext Ax == b check: MATCH\n\n";

  cout << "[Worklet 3] Entering Secure Computation Domain...\n";
  const size_t n_parties = 3;

  cout << "  3.1 Secret sharing vector x across " << n_parties << " parties:\n";
  auto x_shares = share(x, n_parties);
  for (size_t i = 0; i < n_parties; ++i) {
    cout << "      Party " << i << " share of x: ["
         << x_shares[i][0] << ", " << x_shares[i][1] << "]\n";
  }

  Vector<Field> q(2);
  q[0] = Field(2); q[1] = Field(5);
  cout << "  3.2 Secret sharing query vector q = [2, 5] across " << n_parties << " parties:\n";
  auto q_shares = share(q, n_parties);

  cout << "  3.3 Performing local secure addition: shares(x) + shares(q)...\n";
  auto sum_shares = secure_add(x_shares, q_shares);
  auto sum_reconstructed = reconstruct(sum_shares);
  Vector<Field> plain_sum(2);
  plain_sum[0] = x[0] + q[0];
  plain_sum[1] = x[1] + q[1];
  assert(verify(sum_reconstructed, plain_sum, true, "Secure Addition Check"));
  cout << "      Reconstructed sum: [" << sum_reconstructed[0]
       << ", " << sum_reconstructed[1] << "] (Matches plaintext x + q)\n";

  cout << "  3.4 Computing Private Inner Product <x, q>...\n";
  Field secure_dot = private_inner_product(x_shares, q_shares);
  Field plain_dot = (x[0] * q[0]) + (x[1] * q[1]);

  cout << "      Secure Inner Product Result: " << secure_dot << "\n";
  cout << "      Plaintext Expected Result:   " << plain_dot << "\n";
  assert(verify(secure_dot, plain_dot, true, "Private Inner Product Check"));
  cout << "      Verification Engine: MATCH [SUCCESS]\n\n";

  cout << "===============================================================\n";
  cout << "   FULL PIPELINE TEST PASSED: ALL 3 WORKLETS INTEGRATED!       \n";
  cout << "===============================================================\n";

  return 0;
}

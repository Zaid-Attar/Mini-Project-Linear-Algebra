#include <cassert>
#include <iostream>
#include <vector>
#include <string>

#include "lasc.hpp"

using namespace std;
using namespace lasc;
using lasc::rank;

void test_worklet1_field_and_types() {
  cout << "[Testing Worklet 1: Field Arithmetic & Core Types]...\n";
  constexpr uint64_t P = 97;
  using F = FieldElement<P>;

  // 1. Basic Field Axioms
  F a(45), b(60);
  assert((a + b).value() == (45 + 60) % 97);
  assert((a - b).value() == (45 - 60 + 97) % 97);
  assert((a * b).value() == (45 * 60) % 97);

  // 2. Multiplicative Inverse via Extended Euclidean Algorithm
  F inv_a = a.inverse();
  assert((a * inv_a).is_one());

  // 3. Division
  F q = b / a;
  assert(q * a == b);

  // 4. Division by zero throws
  bool div_zero_caught = false;
  try {
    F z = F::zero();
    z.inverse();
  } catch (const DivisionByZeroError&) {
    div_zero_caught = true;
  }
  assert(div_zero_caught);

  // 5. Vectors
  Vector<F> v1({F(3), F(7), F(2)});
  Vector<F> v2({F(4), F(1), F(5)});
  Vector<F> v_sum = v1 + v2;
  assert(v_sum[0] == F(7) && v_sum[1] == F(8) && v_sum[2] == F(7));
  assert(v1.dot(v2) == F(29)); // 3*4 + 7*1 + 2*5 = 12 + 7 + 10 = 29 mod 97

  // 6. Matrices
  Matrix<F> m1(2, 2);
  m1(0, 0) = F(1); m1(0, 1) = F(2);
  m1(1, 0) = F(3); m1(1, 1) = F(4);
  Matrix<F> m1_t = m1.transpose();
  assert(m1_t(0, 1) == F(3) && m1_t(1, 0) == F(2));

  cout << "  -> Worklet 1 PASSED!\n";
}

void test_worklet2_linear_algebra_algorithms() {
  cout << "[Testing Worklet 2: Linear Algebra Algorithms]...\n";
  constexpr uint64_t P = 97;
  using F = FieldElement<P>;

  // 1. Determinant
  Matrix<F> A(2, 2);
  A(0, 0) = F(3); A(0, 1) = F(1);
  A(1, 0) = F(1); A(1, 1) = F(2);
  // det = 3*2 - 1*1 = 5 mod 97
  assert(determinant(A) == F(5));

  // 2. Rank
  assert(lasc::rank(A) == 2);

  // Rank of linearly dependent matrix
  Matrix<F> A_dep(2, 2);
  A_dep(0, 0) = F(2); A_dep(0, 1) = F(4);
  A_dep(1, 0) = F(4); A_dep(1, 1) = F(8);
  assert(lasc::rank(A_dep) == 1);

  // 3. Matrix Inverse
  Matrix<F> A_inv = matrix_inverse(A);
  Matrix<F> prod = A * A_inv;
  assert(prod(0, 0).is_one() && prod(0, 1).is_zero());
  assert(prod(1, 0).is_zero() && prod(1, 1).is_one());

  // 4. System Solve Ax = b
  Vector<F> b({F(9), F(8)});
  Vector<F> x = solve(A, b);
  // 3*x0 + 1*x1 = 9 => 3*2 + 1*3 = 9
  // 1*x0 + 2*x1 = 8 => 1*2 + 2*3 = 8
  assert(x[0] == F(2) && x[1] == F(3));

  cout << "  -> Worklet 2 PASSED!\n";
}

void test_worklet3_secure_computation() {
  cout << "[Testing Worklet 3: Secure Multi-Party Computation]...\n";
  constexpr uint64_t P = 97;
  using F = FieldElement<P>;

  // 1. Additive Secret Sharing & Reconstruction of Scalar
  F secret_scalar(42);
  auto shares_s = share(secret_scalar, 3);
  assert(shares_s.size() == 3);
  assert(reconstruct(shares_s) == secret_scalar);

  // 2. Secret Sharing of Vectors
  Vector<F> secret_vec({F(10), F(25), F(80)});
  auto shares_v = share(secret_vec, 3);
  assert(shares_v.size() == 3);
  Vector<F> rec_v = reconstruct(shares_v);
  assert(rec_v == secret_vec);

  // 3. Share-Wise Secure Addition (Zero Communication)
  Vector<F> secret_v2({F(15), F(30), F(5)});
  auto shares_v2 = share(secret_v2, 3);
  auto sum_shares = secure_add(shares_v, shares_v2);
  Vector<F> rec_sum = reconstruct(sum_shares);
  assert(rec_sum == (secret_vec + secret_v2));

  // 4. Private Inner Product
  Vector<F> va({F(3), F(7), F(2)});
  Vector<F> vb({F(4), F(1), F(5)});
  auto va_shares = share(va, 3);
  auto vb_shares = share(vb, 3);
  F secure_dot = private_inner_product(va_shares, vb_shares);
  F plain_dot = va.dot(vb);
  assert(secure_dot == plain_dot);
  assert(secure_dot == F(29));

  // 5. Verification Engine
  assert(Verifier<P>::verify(secure_dot, plain_dot, true, "Unit Test Dot Product"));

  // 6. Security & Error Handling Checks
  bool caught_min_shares = false;
  try {
    share(secret_scalar, 1);
  } catch (const invalid_argument&) {
    caught_min_shares = true;
  }
  assert(caught_min_shares);

  bool caught_empty_reconstruct = false;
  try {
    vector<F> empty_shares;
    reconstruct(empty_shares);
  } catch (const invalid_argument&) {
    caught_empty_reconstruct = true;
  }
  assert(caught_empty_reconstruct);

  cout << "  -> Worklet 3 PASSED!\n";
}

int main() {
  cout << "========================================================\n";
  cout << "     LASC LIBRARY INTEGRATED TEST SUITE (ALL WORKLETS)   \n";
  cout << "========================================================\n\n";

  test_worklet1_field_and_types();
  test_worklet2_linear_algebra_algorithms();
  test_worklet3_secure_computation();

  cout << "\n========================================================\n";
  cout << "  ALL 3 WORKLETS SUCCESSFULLY INTEGRATED AND VERIFIED!  \n";
  cout << "========================================================\n";

  return 0;
}

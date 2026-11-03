#include "test_framework.hpp"
#include <lasc/lasc.hpp>

TEST_CASE(SecureComputation, SecretSharingScalar) {
  using Field = lasc::FieldElement<97>;
  Field secret(42);
  auto shares = lasc::share(secret, 3);
  ASSERT_EQUALS(shares.size(), 3ULL);
  Field sum = shares[0] + shares[1] + shares[2];
  ASSERT_TRUE(sum == secret);

  Field reconstructed = lasc::reconstruct(shares);
  ASSERT_TRUE(reconstructed == secret);
}

TEST_CASE(SecureComputation, SecretSharingVector) {
  using Field = lasc::FieldElement<97>;
  lasc::Vector<Field> secret_v({Field(3), Field(7), Field(2)});
  auto v_shares = lasc::share(secret_v, 3);
  ASSERT_EQUALS(v_shares.size(), 3ULL);

  auto recon_v = lasc::reconstruct(v_shares);
  ASSERT_TRUE(recon_v == secret_v);
}

TEST_CASE(SecureComputation, SecureAddition) {
  using Field = lasc::FieldElement<97>;
  Field a(42), b(30);
  auto sa = lasc::share(a, 3);
  auto sb = lasc::share(b, 3);
  auto sc = lasc::secure_add(sa, sb);
  Field res = lasc::reconstruct(sc);
  ASSERT_EQUALS(res.value(), 72ULL);

  // Vector addition
  lasc::Vector<Field> va({Field(3), Field(7)});
  lasc::Vector<Field> vb({Field(4), Field(1)});
  auto sva = lasc::share(va, 3);
  auto svb = lasc::share(vb, 3);
  auto svc = lasc::secure_add(sva, svb);
  auto recon_vec = lasc::reconstruct(svc);
  ASSERT_EQUALS(recon_vec[0].value(), 7ULL);
  ASSERT_EQUALS(recon_vec[1].value(), 8ULL);
}

TEST_CASE(SecureComputation, BeaverTripleMultiplication) {
  using Field = lasc::FieldElement<97>;
  Field a(15), b(6);
  auto sa = lasc::share(a, 3);
  auto sb = lasc::share(b, 3);

  auto triple = lasc::generate_beaver_triple<97>(3);
  auto prod_shares = lasc::secure_multiply(sa, sb, triple);
  Field res = lasc::reconstruct(prod_shares);

  // 15 * 6 = 90 mod 97
  ASSERT_EQUALS(res.value(), 90ULL);
}

TEST_CASE(SecureComputation, PrivateInnerProduct) {
  using Field = lasc::FieldElement<97>;
  // [3, 7, 2] . [4, 1, 5] = 12 + 7 + 10 = 29 mod 97
  lasc::Vector<Field> va({Field(3), Field(7), Field(2)});
  lasc::Vector<Field> vb({Field(4), Field(1), Field(5)});

  auto sva = lasc::share(va, 3);
  auto svb = lasc::share(vb, 3);

  Field secure_dot = lasc::private_inner_product(sva, svb);
  ASSERT_EQUALS(secure_dot.value(), 29ULL);

  Field plain_dot = va.dot(vb);
  ASSERT_TRUE(lasc::verify(secure_dot, plain_dot, true, "Inner product verification"));
}

TEST_CASE(SecureComputation, PrivateMatrixProduct) {
  using Field = lasc::FieldElement<97>;

  lasc::Matrix<Field> A({{Field(1), Field(2)}, {Field(3), Field(4)}});
  lasc::Matrix<Field> B({{Field(2), Field(0)}, {Field(1), Field(2)}});

  auto a_shares = lasc::share(A, 3);
  auto b_shares = lasc::share(B, 3);

  auto secure_c = lasc::private_matrix_product(a_shares, b_shares);
  auto plain_c = A * B;

  ASSERT_TRUE(lasc::verify(secure_c, plain_c, true, "Private matrix product verification"));
}

int main() {
  return lasc::test::TestRegistry::instance().run_all();
}

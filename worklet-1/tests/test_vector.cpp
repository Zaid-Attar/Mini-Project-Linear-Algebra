// ==============================================================================
// Answers to V1..V8 pinned from headers:
// V1: main() returns lasc::test::TestRegistry::instance().run_all(argc, argv)
// V2: Multiplication uses __int128 when __SIZEOF_INT128__ is defined
// V3: Matrix has operator*, operator-, scalar *, transpose(), and operator+
// V4: Primality check is static_assert in FieldElement
// V5: is_prime, normalize, and extended_euclid_inverse are inside namespace lasc::detail
// V6: Pinned behaviors:
//     - Vector == Vector different size returns false
//     - Matrix == Matrix different shape returns false
//     - Matrix(0, 0) throws MatrixDimensionError
//     - Matrix({}) throws MatrixDimensionError
//     - Matrix()(r, c) out of bounds throws std::out_of_range
//     - from_canonical asserts v < P in debug builds
//     - extended_euclid_inverse(a, m) with gcd != 1 throws std::runtime_error
// V7: FieldElement does not have pow(); tests use test_support.hpp's pow_ref
// V8: Maximum supported prime is P <= 2^63 - 1 due to int64_t normalization / Euclid casting
// ==============================================================================

#include "test_framework.hpp"
#include "test_support.hpp"
#include "../include/lasc/field_element.hpp"
#include "../include/lasc/matrix.hpp"
#include "../include/lasc/vector.hpp"

#include <numeric>
#include <vector>

using F31 = lasc::FieldElement<31>;
using V = lasc::Vector<F31>;

// --- Existing Tests (Preserved Intact) ---

TEST_CASE(VectorCore, DefaultAndParameterizedConstructors) {
  V v1 = {F31(3), F31(7), F31(2)};
  V v2 = {F31(4), F31(1), F31(5)};

  ASSERT_EQUALS(v1.size(), 3);
  ASSERT_EQUALS(v2.size(), 3);
  ASSERT_FALSE(v1.empty());
}

TEST_CASE(VectorCore, ElementAccessAndImmutability) {
  V v1 = {F31(3), F31(7), F31(2)};
  V v2 = {F31(4), F31(1), F31(5)};

  ASSERT_EQUALS(v1[0].value(), 3);
  ASSERT_EQUALS(v1[1].value(), 7);
  ASSERT_EQUALS(v1[2].value(), 2);
  ASSERT_EQUALS(v1.at(0).value(), 3);

  ASSERT_EQUALS(v1[0].value(), 3);
  ASSERT_EQUALS(v1[1].value(), 7);
  ASSERT_EQUALS(v1[2].value(), 2);
  ASSERT_EQUALS(v2[0].value(), 4);
  ASSERT_EQUALS(v2[1].value(), 1);
  ASSERT_EQUALS(v2[2].value(), 5);
}

TEST_CASE(VectorErrors, OutOfBounds) {
  V v1 = {F31(3), F31(7), F31(2)};
  ASSERT_THROWS(v1.at(3), std::out_of_range);
}

TEST_CASE(VectorAlgebra, DotProduct) {
  V v1 = {F31(3), F31(7), F31(2)};
  V v2 = {F31(4), F31(1), F31(5)};

  F31 dot = v1.dot(v2);
  ASSERT_EQUALS(dot.value(), 29);
  ASSERT_TRUE(v1.dot(v2) == v2.dot(v1));
}

TEST_CASE(VectorAlgebra, AdditionAndCommutativity) {
  V v1 = {F31(3), F31(7), F31(2)};
  V v2 = {F31(4), F31(1), F31(5)};

  V sum1 = v1 + v2;
  V sum2 = v2 + v1;

  ASSERT_TRUE(sum1 == sum2);
  ASSERT_EQUALS(sum1[0].value(), 7);
  ASSERT_EQUALS(sum1[1].value(), 8);
  ASSERT_EQUALS(sum1[2].value(), 7);
}

TEST_CASE(VectorAlgebra, ScalarMultiplication) {
  V v = {F31(3), F31(7), F31(2)};
  F31 scalar(3);

  V scaled = scalar * v;
  ASSERT_EQUALS(scaled[0].value(), 9);
  ASSERT_EQUALS(scaled[1].value(), 21);
  ASSERT_EQUALS(scaled[2].value(), 6);
}

TEST_CASE(VectorAlgebra, NegationAndZeroIdentity) {
  V v = {F31(3), F31(7), F31(2)};
  V neg_v = -v;

  ASSERT_EQUALS(neg_v[0].value(), (31 - 3));
  ASSERT_EQUALS(neg_v[1].value(), (31 - 7));
  ASSERT_EQUALS(neg_v[2].value(), (31 - 2));

  V sum = v + neg_v;
  for (std::size_t i = 0; i < sum.size(); ++i) {
    ASSERT_TRUE(sum[i].is_zero());
  }

  V zero_vec(3);
  V sum_identity = v + zero_vec;
  ASSERT_TRUE(sum_identity == v);
}

TEST_CASE(VectorAlgebra, ModularWrapF7) {
  using F7 = lasc::FieldElement<7>;
  lasc::Vector<F7> v1 = {F7(3), F7(7), F7(2)};
  lasc::Vector<F7> v2 = {F7(4), F7(1), F7(5)};

  ASSERT_EQUALS(v1[0].value(), 3);
  ASSERT_EQUALS(v1[1].value(), 0);
  ASSERT_EQUALS(v1[2].value(), 2);

  F7 dot_f7 = v1.dot(v2);
  ASSERT_EQUALS(dot_f7.value(), 1);
}

TEST_CASE(MatrixVectorInteroperability, MultiplicationAndErrors) {
  using F7 = lasc::FieldElement<7>;

  std::vector<std::vector<F7>> grid = {
    {F7(1), F7(2), F7(3)},
    {F7(4), F7(5), F7(6)}
  };
  lasc::Matrix<F7> mat(grid);
  lasc::Vector<F7> vec = {F7(2), F7(1), F7(3)};

  // Row 0: 1*2 + 2*1 + 3*3 = 13 = 6 mod 7
  // Row 1: 4*2 + 5*1 + 6*3 = 31 = 3 mod 7
  lasc::Vector<F7> res = mat * vec;

  ASSERT_EQUALS(res.size(), 2);
  ASSERT_EQUALS(res[0].value(), 6);
  ASSERT_EQUALS(res[1].value(), 3);

  // Incompatible dimensions check
  lasc::Vector<F7> bad_vec = {F7(1), F7(2)};
  ASSERT_THROWS((void)(mat * bad_vec), lasc::VectorDimensionError);
}

// --- Section 5.4 New Tests: VC01 .. VC13 ---

TEST_CASE(VC01_Constructors_SizeAndEmpty) {
  using F7 = lasc::FieldElement<7>;
  lasc::Vector<F7> v_empty;
  ASSERT_TRUE(v_empty.empty());
  ASSERT_EQUALS(v_empty.size(), 0);

  lasc::Vector<F7> v_zero_len(0);
  ASSERT_TRUE(v_zero_len.empty());
  ASSERT_EQUALS(v_zero_len.size(), 0);

  lasc::Vector<F7> v_sized(5);
  ASSERT_FALSE(v_sized.empty());
  ASSERT_EQUALS(v_sized.size(), 5);
  for (size_t i = 0; i < 5; ++i) {
    ASSERT_TRUE(v_sized[i].is_zero());
  }

  lasc::Vector<F7> v_init(4, F7(3));
  ASSERT_EQUALS(v_init.size(), 4);
  for (size_t i = 0; i < 4; ++i) {
    ASSERT_EQUALS(v_init[i].value(), 3);
  }

  std::vector<F7> std_vec = {F7(1), F7(2), F7(4)};
  lasc::Vector<F7> v_from_std(std_vec);
  ASSERT_EQUALS(v_from_std.size(), 3);
  ASSERT_EQUALS(v_from_std[1].value(), 2);

  // Copy and move
  lasc::Vector<F7> v_copy(v_from_std);
  ASSERT_TRUE(v_copy == v_from_std);
  lasc::Vector<F7> v_move(std::move(v_copy));
  ASSERT_TRUE(v_move == v_from_std);
}

TEST_CASE(VC02_IndexBounds_Exceptions) {
  using F7 = lasc::FieldElement<7>;
  lasc::Vector<F7> v = {F7(1), F7(2), F7(3)};
  ASSERT_EQUALS(v[0].value(), 1);
  ASSERT_EQUALS(v[2].value(), 3);
  ASSERT_THROWS(v[3], std::out_of_range);
  ASSERT_THROWS(v[SIZE_MAX], std::out_of_range);

  const lasc::Vector<F7> cv = v;
  ASSERT_EQUALS(cv[0].value(), 1);
  ASSERT_THROWS(cv[3], std::out_of_range);

  lasc::Vector<F7> empty_v;
  ASSERT_THROWS(empty_v[0], std::out_of_range);
}

TEST_CASE(VC03_AddSub_AxiomsAndNegation) {
  using F7 = lasc::FieldElement<7>;
  auto rng = lasc::test::make_test_rng();
  for (size_t n : {1, 2, 3, 10, 100}) {
    auto a = lasc::test::random_vector<7>(n, rng);
    auto b = lasc::test::random_vector<7>(n, rng);
    auto z = lasc::Vector<F7>(n);

    // Commutativity
    ASSERT_TRUE(a + b == b + a);
    // Zero identity
    ASSERT_TRUE(a + z == a);
    ASSERT_TRUE(z + a == a);
    // Subtraction inverse
    ASSERT_TRUE(a - a == z);
    ASSERT_TRUE((a + b) - b == a);
    ASSERT_TRUE(a + (-a) == z);
    ASSERT_TRUE(-(-a) == a);
  }
}

TEST_CASE(VC04_Scale_DistributivityAndInverse) {
  using F7 = lasc::FieldElement<7>;
  auto rng = lasc::test::make_test_rng();
  auto v = lasc::test::random_vector<7>(20, rng);
  auto u = lasc::test::random_vector<7>(20, rng);
  lasc::Vector<F7> z(20);

  ASSERT_TRUE(F7(0) * v == z);
  ASSERT_TRUE(F7(1) * v == v);
  ASSERT_TRUE(F7(-1) * v == -v);
  ASSERT_TRUE(F7(7) * v == z);
  ASSERT_TRUE(F7(8) * v == v);

  F7 s(3), t(5);
  // Distributivity over vector addition: s * (u + v) == s*u + s*v
  ASSERT_TRUE(s * (u + v) == (s * u) + (s * v));
  // Distributivity over scalar addition: (s + t) * v == s*v + t*v
  ASSERT_TRUE((s + t) * v == (s * v) + (t * v));
  // Associativity of scaling: (s * t) * v == s * (t * v)
  ASSERT_TRUE((s * t) * v == s * (t * v));
  // Invertibility: (s * v) * s^-1 == v
  ASSERT_TRUE(s.inverse() * (s * v) == v);
}

TEST_CASE(VC05_Dot_BilinearityAndCommutativity) {
  using F7 = lasc::FieldElement<7>;
  using F11 = lasc::FieldElement<11>;

  lasc::Vector<F7> u7 = {F7(1), F7(2), F7(3)};
  lasc::Vector<F7> v7 = {F7(4), F7(5), F7(6)};
  ASSERT_EQUALS(u7.dot(v7).value(), 4);  // 32 mod 7 = 4

  lasc::Vector<F11> u11 = {F11(1), F11(2), F11(3)};
  lasc::Vector<F11> v11 = {F11(4), F11(5), F11(6)};
  ASSERT_EQUALS(u11.dot(v11).value(), 10);  // 32 mod 11 = 10

  auto rng = lasc::test::make_test_rng();
  auto a = lasc::test::random_vector<7>(15, rng);
  auto b = lasc::test::random_vector<7>(15, rng);
  auto c = lasc::test::random_vector<7>(15, rng);
  lasc::Vector<F7> z(15);

  // Commutative
  ASSERT_TRUE(a.dot(b) == b.dot(a));
  // Bilinear
  ASSERT_TRUE(a.dot(b + c) == a.dot(b) + a.dot(c));
  ASSERT_TRUE((F7(3) * a).dot(b) == F7(3) * a.dot(b));
  // Dot with zero
  ASSERT_TRUE(a.dot(z).is_zero());
}

TEST_CASE(VC06_DimensionMismatch_Errors) {
  using F7 = lasc::FieldElement<7>;
  lasc::Vector<F7> v3(3), v4(4), v0(0), v1(1), v1000(1000);

  ASSERT_THROWS_MSG(v3 + v4, lasc::VectorDimensionError);
  ASSERT_THROWS_MSG(v3 - v4, lasc::VectorDimensionError);
  ASSERT_THROWS_MSG(v3.dot(v4), lasc::VectorDimensionError);

  ASSERT_THROWS_MSG(v0 + v1, lasc::VectorDimensionError);
  ASSERT_THROWS_MSG(v1.dot(v1000), lasc::VectorDimensionError);

  // Pinned behavior V6: Vector == Vector with different sizes returns false, never throws
  ASSERT_FALSE(v3 == v4);
  ASSERT_TRUE(v3 != v4);
}

TEST_CASE(VC07_ModularWrap_F7AndLarge) {
  using F7 = lasc::FieldElement<7>;
  lasc::Vector<F7> a = {F7(5), F7(6), F7(3)};
  lasc::Vector<F7> b = {F7(4), F7(2), F7(6)};
  lasc::Vector<F7> sum = a + b;
  ASSERT_EQUALS(sum[0].value(), 2);
  ASSERT_EQUALS(sum[1].value(), 1);
  ASSERT_EQUALS(sum[2].value(), 2);

  using F21 = lasc::FieldElement<2147483647>;
  lasc::Vector<F21> va = {F21(2147483646), F21(2147483646)};
  lasc::Vector<F21> vb = {F21(2), F21(3)};
  lasc::Vector<F21> vsum = va + vb;
  ASSERT_EQUALS(vsum[0].value(), 1);
  ASSERT_EQUALS(vsum[1].value(), 2);
}

TEST_CASE(VC08_Equality_SymmetryAndMismatch) {
  using F7 = lasc::FieldElement<7>;
  auto rng = lasc::test::make_test_rng();
  auto v = lasc::test::random_vector<7>(1000, rng);
  ASSERT_TRUE(v == v);

  auto v_diff0 = v;
  v_diff0[0] = v_diff0[0] + F7(1);
  ASSERT_TRUE(v != v_diff0);

  auto v_diff500 = v;
  v_diff500[500] = v_diff500[500] + F7(1);
  ASSERT_TRUE(v != v_diff500);

  auto v_diff999 = v;
  v_diff999[999] = v_diff999[999] + F7(1);
  ASSERT_TRUE(v != v_diff999);
}

TEST_CASE(VC09_Iterators_RangeForAndAccumulate) {
  using F7 = lasc::FieldElement<7>;
  lasc::Vector<F7> v = {F7(1), F7(2), F7(3), F7(4), F7(5)};

  F7 manual_sum = F7::zero();
  for (size_t i = 0; i < v.size(); ++i) {
    manual_sum += v[i];
  }

  F7 range_sum = F7::zero();
  for (const auto& elem : v) {
    range_sum += elem;
  }
  ASSERT_EQUALS(range_sum.value(), manual_sum.value());

  F7 acc_sum = std::accumulate(v.cbegin(), v.cend(), F7::zero());
  ASSERT_EQUALS(acc_sum.value(), manual_sum.value());
}

TEST_CASE(VC10_Immutability_OperandsUnchanged) {
  using F7 = lasc::FieldElement<7>;
  auto rng = lasc::test::make_test_rng();
  auto u = lasc::test::random_vector<7>(10, rng);
  auto v = lasc::test::random_vector<7>(10, rng);
  auto u_saved = u;
  auto v_saved = v;

  auto sum = u + v;
  auto diff = u - v;
  auto scaled = F7(3) * u;
  auto dot_prod = u.dot(v);
  (void)sum; (void)diff; (void)scaled; (void)dot_prod;

  ASSERT_TRUE(u == u_saved);
  ASSERT_TRUE(v == v_saved);
}

TEST_CASE(VC11_Conversions_ToRowAndColMatrix) {
  using F7 = lasc::FieldElement<7>;
  lasc::Vector<F7> v = {F7(2), F7(5), F7(1)};

  auto row_mat = v.to_row_matrix();
  ASSERT_EQUALS(row_mat.rows(), 1);
  ASSERT_EQUALS(row_mat.cols(), 3);
  for (size_t j = 0; j < 3; ++j) {
    ASSERT_EQUALS(row_mat(0, j).value(), v[j].value());
  }

  auto col_mat = v.to_col_matrix();
  ASSERT_EQUALS(col_mat.rows(), 3);
  ASSERT_EQUALS(col_mat.cols(), 1);
  for (size_t i = 0; i < 3; ++i) {
    ASSERT_EQUALS(col_mat(i, 0).value(), v[i].value());
  }

  lasc::Vector<F7> empty_v;
  ASSERT_THROWS(empty_v.to_row_matrix(), lasc::VectorDimensionError);
  ASSERT_THROWS(empty_v.to_col_matrix(), lasc::VectorDimensionError);
}

TEST_CASE(VC12_DoubleSanity_FloatingPointOps) {
  lasc::Vector<double> u = {1.5, -2.0, 3.25};
  lasc::Vector<double> v = {0.5, 4.0, 1.0};

  auto sum = u + v;
  ASSERT_NEAR(sum[0], 2.0, 1e-12);
  ASSERT_NEAR(sum[1], 2.0, 1e-12);
  ASSERT_NEAR(sum[2], 4.25, 1e-12);

  auto scaled = 2.0 * u;
  ASSERT_NEAR(scaled[0], 3.0, 1e-12);
  ASSERT_NEAR(scaled[1], -4.0, 1e-12);
  ASSERT_NEAR(scaled[2], 6.5, 1e-12);

  double dot = u.dot(v);  // 1.5*0.5 + -2.0*4.0 + 3.25*1.0 = 0.75 - 8.0 + 3.25 = -4.0
  ASSERT_NEAR(dot, -4.0, 1e-12);
}

TEST_CASE(VC13_FloatVsField_AssociativityDifference) {
  // Demonstration of floating-point associativity breakdown:
  double d1 = (0.1 + 0.2) + 0.3;
  double d2 = 0.1 + (0.2 + 0.3);
  ASSERT_FALSE(d1 == d2);

  double sum10 = 0.0;
  for (int i = 0; i < 10; ++i) {
    sum10 += 0.1;
  }
  ASSERT_FALSE(sum10 == 1.0);

  // In finite field, exact associativity holds universally:
  using F7 = lasc::FieldElement<7>;
  F7 f1 = (F7(1) + F7(2)) + F7(3);
  F7 f2 = F7(1) + (F7(2) + F7(3));
  ASSERT_TRUE(f1 == f2);
}

int main(int argc, char** argv) {
  return lasc::test::TestRegistry::instance().run_all(argc, argv);
}

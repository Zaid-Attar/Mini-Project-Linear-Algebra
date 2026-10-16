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

#include <vector>

using Field = lasc::FieldElement<7>;
using MatrixF = lasc::Matrix<Field>;

// --- Existing Tests (Preserved Intact) ---

TEST_CASE(MatrixCore, DefaultAndParameterizedConstructors) {
  MatrixF m_empty;
  ASSERT_EQUALS(m_empty.rows(), 0);
  ASSERT_EQUALS(m_empty.cols(), 0);

  MatrixF m_zero(4, 5);
  ASSERT_EQUALS(m_zero.rows(), 4);
  ASSERT_EQUALS(m_zero.cols(), 5);
  ASSERT_TRUE(m_zero(0, 0).is_zero());
}

TEST_CASE(MatrixAlgebra, TransposeIdentity) {
  MatrixF A = {{{Field(1), Field(2)}, {Field(3), Field(4)}}};

  MatrixF A_transpose = A.transpose();
  MatrixF A_double_transpose = A_transpose.transpose();

  ASSERT_TRUE(A == A_double_transpose);
}

TEST_CASE(MatrixErrors, AdditionDimensionMismatch) {
  MatrixF A(2, 2);
  MatrixF B(3, 3);
  ASSERT_THROWS(A + B, lasc::MatrixDimensionError);
}

TEST_CASE(MatrixAlgebra, StandardMultiplication) {
  MatrixF A = {{{Field(3), Field(5)}, {Field(1), Field(4)}}};
  MatrixF I = {{{Field(1), Field(0)}, {Field(0), Field(1)}}};

  MatrixF result = A * I;
  ASSERT_TRUE(result == A);
}

TEST_CASE(MatrixAlgebra, StandardSubtraction) {
  MatrixF A = {{{Field(3), Field(5)}, {Field(1), Field(4)}}};
  MatrixF B = {{{Field(1), Field(0)}, {Field(0), Field(1)}}};
  MatrixF C = {{{Field(2), Field(5)}, {Field(1), Field(3)}}};

  ASSERT_TRUE(C == A - B);
}

// --- Section 5.6 New Tests: MX01 .. MX12 ---

TEST_CASE(MX01_Constructors_ShapesAndValidation) {
  using F7 = lasc::FieldElement<7>;

  // Shapes 1x1, 1xN, Nx1, 3x4
  lasc::Matrix<F7> m1(1, 1);
  ASSERT_EQUALS(m1.rows(), 1);
  ASSERT_EQUALS(m1.cols(), 1);
  ASSERT_TRUE(m1.is_square());

  lasc::Matrix<F7> m1x5(1, 5);
  ASSERT_EQUALS(m1x5.rows(), 1);
  ASSERT_EQUALS(m1x5.cols(), 5);
  ASSERT_FALSE(m1x5.is_square());

  lasc::Matrix<F7> m5x1(5, 1);
  ASSERT_EQUALS(m5x1.rows(), 5);
  ASSERT_EQUALS(m5x1.cols(), 1);
  ASSERT_FALSE(m5x1.is_square());

  lasc::Matrix<F7> m3x4(3, 4);
  ASSERT_EQUALS(m3x4.rows(), 3);
  ASSERT_EQUALS(m3x4.cols(), 4);

  // Ragged grid throws MatrixDimensionError
  std::vector<std::vector<F7>> ragged = {
      {F7(1), F7(2)},
      {F7(3)}
  };
  ASSERT_THROWS_MSG((void)lasc::Matrix<F7>(ragged), lasc::MatrixDimensionError);

  // Pinned behaviors V6:
  ASSERT_THROWS_MSG(lasc::Matrix<F7>(0, 0), lasc::MatrixDimensionError);
  ASSERT_THROWS_MSG(lasc::Matrix<F7>(0, 5), lasc::MatrixDimensionError);
  ASSERT_THROWS_MSG(lasc::Matrix<F7>(std::vector<std::vector<F7>>{}), lasc::MatrixDimensionError);
}

TEST_CASE(MX02_ElementAccess_IndexingAndBounds) {
  using F7 = lasc::FieldElement<7>;
  lasc::Matrix<F7> M(3, 4);
  for (size_t i = 0; i < 3; ++i) {
    for (size_t j = 0; j < 4; ++j) {
      M(i, j) = F7(i * 4 + j);
    }
  }

  const auto& const_M = M;
  for (size_t i = 0; i < 3; ++i) {
    for (size_t j = 0; j < 4; ++j) {
      ASSERT_EQUALS(const_M(i, j).value(), (i * 4 + j) % 7);
    }
  }

  // Pinned behavior V6: out-of-range throws std::out_of_range
  ASSERT_THROWS(M(3, 0), std::out_of_range);
  ASSERT_THROWS(M(0, 4), std::out_of_range);
  ASSERT_THROWS(const_M(5, 5), std::out_of_range);
}

TEST_CASE(MX03_Transpose_VariousShapes) {
  using F7 = lasc::FieldElement<7>;
  auto rng = lasc::test::make_test_rng();

  for (auto [r, c] : std::vector<std::pair<size_t, size_t>>{
           {1, 1}, {1, 7}, {7, 1}, {3, 4}, {10, 10}, {100, 37}}) {
    auto A = lasc::test::random_matrix<7>(r, c, rng);
    auto AT = A.transpose();
    ASSERT_EQUALS(AT.rows(), c);
    ASSERT_EQUALS(AT.cols(), r);

    for (size_t i = 0; i < r; ++i) {
      for (size_t j = 0; j < c; ++j) {
        ASSERT_EQUALS(AT(j, i).value(), A(i, j).value());
      }
    }
    ASSERT_TRUE(AT.transpose() == A);
  }

  // Identity matrix transpose: I^T == I
  lasc::Matrix<F7> I(5, 5);
  for (size_t i = 0; i < 5; ++i) I(i, i) = F7(1);
  ASSERT_TRUE(I.transpose() == I);
}

TEST_CASE(MX04_Addition_AxiomsAndMismatches) {
  using F7 = lasc::FieldElement<7>;
  auto rng = lasc::test::make_test_rng();
  auto A = lasc::test::random_matrix<7>(3, 4, rng);
  auto B = lasc::test::random_matrix<7>(3, 4, rng);
  auto C = lasc::test::random_matrix<7>(3, 4, rng);
  lasc::Matrix<F7> Z(3, 4);

  // Commutative, Associative, Zero Identity
  ASSERT_TRUE(A + B == B + A);
  ASSERT_TRUE((A + B) + C == A + (B + C));
  ASSERT_TRUE(A + Z == A);

  // (A + B)^T == A^T + B^T
  ASSERT_TRUE((A + B).transpose() == A.transpose() + B.transpose());

  // Dimension mismatches throw MatrixDimensionError
  lasc::Matrix<F7> m2x3(2, 3), m3x2(3, 2), m2x4(2, 4), m1x1(1, 1), m2x2(2, 2);
  ASSERT_THROWS_MSG(m2x3 + m3x2, lasc::MatrixDimensionError);
  ASSERT_THROWS_MSG(m2x3 + m2x4, lasc::MatrixDimensionError);
  ASSERT_THROWS_MSG(m1x1 + m2x2, lasc::MatrixDimensionError);
}

TEST_CASE(MX05_SubNeg_Properties) {
  using F7 = lasc::FieldElement<7>;
  auto rng = lasc::test::make_test_rng();
  auto A = lasc::test::random_matrix<7>(4, 4, rng);
  auto B = lasc::test::random_matrix<7>(4, 4, rng);
  lasc::Matrix<F7> Z(4, 4);

  ASSERT_TRUE(A - A == Z);
  ASSERT_TRUE((A + B) - B == A);
}

TEST_CASE(MX06_ScalarMul_Distributivity) {
  using F7 = lasc::FieldElement<7>;
  auto rng = lasc::test::make_test_rng();
  auto A = lasc::test::random_matrix<7>(4, 4, rng);
  auto B = lasc::test::random_matrix<7>(4, 4, rng);
  lasc::Matrix<F7> Z(4, 4);

  ASSERT_TRUE(F7(0) * A == Z);
  ASSERT_TRUE(A * F7(0) == Z);
  ASSERT_TRUE(F7(1) * A == A);
  ASSERT_TRUE(F7(7) * A == Z);

  F7 s(3);
  ASSERT_TRUE(s * (A + B) == s * A + s * B);
}

TEST_CASE(MX07_Multiplication_KnownAnswersAndAxioms) {
  // P = 7
  {
    using F7 = lasc::FieldElement<7>;
    lasc::Matrix<F7> A = {{{F7(1), F7(2)}, {F7(3), F7(4)}}};
    lasc::Matrix<F7> B = {{{F7(5), F7(6)}, {F7(7), F7(8)}}};

    lasc::Matrix<F7> exp_AB = {{{F7(5), F7(1)}, {F7(1), F7(1)}}};
    lasc::Matrix<F7> exp_BA = {{{F7(2), F7(6)}, {F7(3), F7(4)}}};

    ASSERT_TRUE(A * B == exp_AB);
    ASSERT_TRUE(B * A == exp_BA);
    ASSERT_TRUE(A * B != B * A);  // Non-commutative witness
  }

  // P = 11
  {
    using F11 = lasc::FieldElement<11>;
    lasc::Matrix<F11> A = {{{F11(1), F11(2)}, {F11(3), F11(4)}}};
    lasc::Matrix<F11> B = {{{F11(5), F11(6)}, {F11(7), F11(8)}}};
    lasc::Matrix<F11> exp_AB = {{{F11(8), F11(0)}, {F11(10), F11(6)}}};
    ASSERT_TRUE(A * B == exp_AB);
  }

  // 2x3 times 3x2:
  // A = [[1,2,3],[4,5,6]], B = [[7,8],[9,10],[11,12]]
  // Integers: [[58, 64], [139, 154]]
  // F7:  [[2, 1], [6, 0]]
  // F11: [[3, 9], [7, 0]]
  {
    using F7 = lasc::FieldElement<7>;
    lasc::Matrix<F7> A = {{{F7(1), F7(2), F7(3)}, {F7(4), F7(5), F7(6)}}};
    lasc::Matrix<F7> B = {{{F7(7), F7(8)}, {F7(9), F7(10)}, {F7(11), F7(12)}}};
    lasc::Matrix<F7> exp = {{{F7(2), F7(1)}, {F7(6), F7(0)}}};
    ASSERT_TRUE(A * B == exp);
  }

  {
    using F11 = lasc::FieldElement<11>;
    lasc::Matrix<F11> A = {{{F11(1), F11(2), F11(3)}, {F11(4), F11(5), F11(6)}}};
    lasc::Matrix<F11> B = {{{F11(7), F11(8)}, {F11(9), F11(10)}, {F11(11), F11(12)}}};
    lasc::Matrix<F11> exp = {{{F11(3), F11(9)}, {F11(7), F11(0)}}};
    ASSERT_TRUE(A * B == exp);
  }

  // Dimension mismatch
  using F7 = lasc::FieldElement<7>;
  lasc::Matrix<F7> m2x3(2, 3);
  ASSERT_THROWS_MSG(m2x3 * m2x3, lasc::MatrixDimensionError);

  // 1xn * nx1 == 1x1 equal to dot
  lasc::Vector<F7> u = {F7(1), F7(2), F7(3)};
  lasc::Vector<F7> v = {F7(4), F7(5), F7(6)};
  auto dot_mat = u.to_row_matrix() * v.to_col_matrix();
  ASSERT_EQUALS(dot_mat.rows(), 1);
  ASSERT_EQUALS(dot_mat.cols(), 1);
  ASSERT_EQUALS(dot_mat(0, 0).value(), u.dot(v).value());
}

TEST_CASE(MX08_RandomAlgebra_Axioms) {
  auto rng = lasc::test::make_test_rng();

  auto A = lasc::test::random_matrix<7>(3, 4, rng);
  auto B = lasc::test::random_matrix<7>(4, 5, rng);
  auto C = lasc::test::random_matrix<7>(5, 2, rng);

  // Associativity: (A * B) * C == A * (B * C)
  ASSERT_TRUE((A * B) * C == A * (B * C));

  // Distributivity: A * (B1 + B2) == A * B1 + A * B2
  auto B2 = lasc::test::random_matrix<7>(4, 5, rng);
  ASSERT_TRUE(A * (B + B2) == (A * B) + (A * B2));

  // Transpose of product: (A * B)^T == B^T * A^T
  ASSERT_TRUE((A * B).transpose() == B.transpose() * A.transpose());
}

TEST_CASE(MX09_MatrixVector_Product) {
  using F11 = lasc::FieldElement<11>;
  lasc::Matrix<F11> A = {{{F11(2), F11(3)}, {F11(1), F11(4)}}};
  lasc::Vector<F11> x = {F11(7), F11(8)};
  auto Ax = A * x;
  ASSERT_EQUALS(Ax.size(), 2);
  ASSERT_EQUALS(Ax[0].value(), 5);  // 2*7 + 3*8 = 14 + 24 = 38 = 5 mod 11
  ASSERT_EQUALS(Ax[1].value(), 6);  // 1*7 + 4*8 = 7 + 32 = 39 = 6 mod 11
}

TEST_CASE(MX10_DoubleSanity_MatrixDouble) {
  lasc::Matrix<double> A = {{{1.0, 2.0}, {3.0, 4.0}}};
  lasc::Matrix<double> B = {{{2.0, 0.5}, {-1.0, 3.0}}};

  auto sum = A + B;
  ASSERT_NEAR(sum(0, 0), 3.0, 1e-12);
  ASSERT_NEAR(sum(0, 1), 2.5, 1e-12);

  auto prod = A * B;
  ASSERT_NEAR(prod(0, 0), 0.0, 1e-12);   // 1*2 + 2*(-1) = 0
  ASSERT_NEAR(prod(0, 1), 6.5, 1e-12);   // 1*0.5 + 2*3 = 6.5
  ASSERT_NEAR(prod(1, 0), 2.0, 1e-12);   // 3*2 + 4*(-1) = 2
  ASSERT_NEAR(prod(1, 1), 13.5, 1e-12);  // 3*0.5 + 4*3 = 13.5
}

TEST_CASE(MX11_Immutability_OperandsUnchanged) {
  auto rng = lasc::test::make_test_rng();
  auto A = lasc::test::random_matrix<7>(3, 3, rng);
  auto B = lasc::test::random_matrix<7>(3, 3, rng);
  auto A_copy = A;
  auto B_copy = B;

  auto C = A * B;
  auto D = A + B;
  auto E = A.transpose();
  (void)C; (void)D; (void)E;

  ASSERT_TRUE(A == A_copy);
  ASSERT_TRUE(B == B_copy);
}

TEST_CASE(MX12_Equality_CornersAndCenter) {
  using F7 = lasc::FieldElement<7>;
  lasc::Matrix<F7> M1(100, 100);
  auto M2 = M1;
  ASSERT_TRUE(M1 == M2);

  // Top-left corner
  M2(0, 0) = F7(1);
  ASSERT_TRUE(M1 != M2);
  M2(0, 0) = F7(0);

  // Top-right corner
  M2(0, 99) = F7(1);
  ASSERT_TRUE(M1 != M2);
  M2(0, 99) = F7(0);

  // Bottom-left corner
  M2(99, 0) = F7(1);
  ASSERT_TRUE(M1 != M2);
  M2(99, 0) = F7(0);

  // Bottom-right corner
  M2(99, 99) = F7(1);
  ASSERT_TRUE(M1 != M2);
  M2(99, 99) = F7(0);

  // Center
  M2(50, 50) = F7(1);
  ASSERT_TRUE(M1 != M2);

  // Pinned behavior V6: shape mismatch returns false, never throws
  lasc::Matrix<F7> M_shape(99, 100);
  ASSERT_FALSE(M1 == M_shape);
}

int main(int argc, char** argv) {
  return lasc::test::TestRegistry::instance().run_all(argc, argv);
}
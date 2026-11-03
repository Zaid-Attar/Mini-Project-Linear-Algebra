#include "test_framework.hpp"
#include <lasc/lasc.hpp>

TEST_CASE(LinearAlgebra, RankAndDeterminant) {
  using F97 = lasc::FieldElement<97>;

  lasc::Matrix<F97> A({{F97(3), F97(1)}, {F97(1), F97(2)}});

  ASSERT_EQUALS(lasc::rank(A), 2ULL);
  // det(A) = 3*2 - 1*1 = 5
  ASSERT_EQUALS(lasc::determinant(A).value(), 5ULL);
}

TEST_CASE(LinearAlgebra, MatrixInverse) {
  using F97 = lasc::FieldElement<97>;

  lasc::Matrix<F97> A({{F97(3), F97(1)}, {F97(1), F97(2)}});
  auto invA = lasc::matrix_inverse(A);

  auto I = A * invA;
  ASSERT_EQUALS(I(0, 0).value(), 1ULL);
  ASSERT_EQUALS(I(0, 1).value(), 0ULL);
  ASSERT_EQUALS(I(1, 0).value(), 0ULL);
  ASSERT_EQUALS(I(1, 1).value(), 1ULL);
}

TEST_CASE(LinearAlgebra, SolveAxEqualsB) {
  using F97 = lasc::FieldElement<97>;

  lasc::Matrix<F97> A({{F97(3), F97(1)}, {F97(1), F97(2)}});
  lasc::Vector<F97> b({F97(9), F97(8)});

  auto x = lasc::solve(A, b);
  // A * x = [3*2 + 1*3, 1*2 + 2*3] = [9, 8]
  ASSERT_EQUALS(x[0].value(), 2ULL);
  ASSERT_EQUALS(x[1].value(), 3ULL);
}

TEST_CASE(LinearAlgebra, SingularMatrixHandling) {
  using F97 = lasc::FieldElement<97>;

  // Linearly dependent rows: row 2 = 2 * row 1
  lasc::Matrix<F97> singular({{F97(1), F97(2)}, {F97(2), F97(4)}});
  lasc::Vector<F97> b({F97(1), F97(2)});

  ASSERT_EQUALS(lasc::rank(singular), 1ULL);
  ASSERT_EQUALS(lasc::determinant(singular).value(), 0ULL);
  ASSERT_THROWS((void)lasc::matrix_inverse(singular), lasc::SingularMatrixError);
  ASSERT_THROWS((void)lasc::solve(singular, b), lasc::SingularMatrixError);
}

int main() {
  return lasc::test::TestRegistry::instance().run_all();
}

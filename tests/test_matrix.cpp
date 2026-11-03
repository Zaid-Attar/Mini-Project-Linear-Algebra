#include "test_framework.hpp"
#include <lasc/field_element.hpp>
#include <lasc/vector.hpp>
#include <lasc/matrix.hpp>

TEST_CASE(MatrixOps, ConstructionAndMultiplication) {
  using F97 = lasc::FieldElement<97>;

  // Matrix A (2x2)
  lasc::Matrix<F97> A({{F97(1), F97(2)}, {F97(3), F97(4)}});
  // Matrix B (2x2)
  lasc::Matrix<F97> B({{F97(2), F97(0)}, {F97(1), F97(2)}});

  // C = A * B
  // C(0,0) = 1*2 + 2*1 = 4
  // C(0,1) = 1*0 + 2*2 = 4
  // C(1,0) = 3*2 + 4*1 = 10
  // C(1,1) = 3*0 + 4*2 = 8
  auto C = A * B;

  ASSERT_EQUALS(C(0, 0).value(), 4ULL);
  ASSERT_EQUALS(C(0, 1).value(), 4ULL);
  ASSERT_EQUALS(C(1, 0).value(), 10ULL);
  ASSERT_EQUALS(C(1, 1).value(), 8ULL);
}

TEST_CASE(MatrixOps, MatrixVectorMultiply) {
  using F97 = lasc::FieldElement<97>;

  lasc::Matrix<F97> A({{F97(3), F97(1)}, {F97(1), F97(2)}});
  lasc::Vector<F97> x({F97(2), F97(3)});

  // b = A * x:
  // b[0] = 3*2 + 1*3 = 9
  // b[1] = 1*2 + 2*3 = 8
  auto b = A * x;

  ASSERT_EQUALS(b[0].value(), 9ULL);
  ASSERT_EQUALS(b[1].value(), 8ULL);
}

TEST_CASE(MatrixErrors, IncompatibleMultiplication) {
  using F97 = lasc::FieldElement<97>;

  lasc::Matrix<F97> A(2, 3);
  lasc::Matrix<F97> B(2, 2);

  ASSERT_THROWS((void)(A * B), lasc::MatrixDimensionError);
}

int main() {
  return lasc::test::TestRegistry::instance().run_all();
}

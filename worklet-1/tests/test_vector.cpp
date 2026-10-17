#include "test_framework.hpp"
#include "../include/lasc/field_element.hpp"
#include "../include/lasc/matrix.hpp"
#include "../include/lasc/vector.hpp"

using F31 = lasc::FieldElement<31>;
using V = lasc::Vector<F31>;

// 1. Core Constructors and Sizes
TEST_CASE(VectorCore, DefaultAndParameterizedConstructors) {
  V v1 = {F31(3), F31(7), F31(2)};
  V v2 = {F31(4), F31(1), F31(5)};

  ASSERT_EQUALS(v1.size(), 3);
  ASSERT_EQUALS(v2.size(), 3);
  ASSERT_FALSE(v1.empty());
}

// 2. Element Access and Immutability Checks
TEST_CASE(VectorCore, ElementAccessAndImmutability) {
  V v1 = {F31(3), F31(7), F31(2)};
  V v2 = {F31(4), F31(1), F31(5)};

  ASSERT_EQUALS(v1[0].value(), 3);
  ASSERT_EQUALS(v1[1].value(), 7);
  ASSERT_EQUALS(v1[2].value(), 2);
  ASSERT_EQUALS(v1.at(0).value(), 3);

  // Immutability check: original vectors remain unchanged
  ASSERT_EQUALS(v1[0].value(), 3);
  ASSERT_EQUALS(v1[1].value(), 7);
  ASSERT_EQUALS(v1[2].value(), 2);
  ASSERT_EQUALS(v2[0].value(), 4);
  ASSERT_EQUALS(v2[1].value(), 1);
  ASSERT_EQUALS(v2[2].value(), 5);
}

// 3. Exception handling for Out of Bounds
TEST_CASE(VectorErrors, OutOfBounds) {
  V v1 = {F31(3), F31(7), F31(2)};

  ASSERT_THROWS(v1.at(3), std::out_of_range);
}

// 4. Dot Product, Hand-Computed Value, and Commutativity
TEST_CASE(VectorAlgebra, DotProduct) {
  V v1 = {F31(3), F31(7), F31(2)};
  V v2 = {F31(4), F31(1), F31(5)};
  
  // [3, 7, 2] · [4, 1, 5]
  // 3*4 + 7*1 + 2*5 = 12 + 7 + 10 = 29 mod 31
  F31 dot = v1.dot(v2);
  ASSERT_EQUALS(dot.value(), 29);

  // Dot product is commutative: v1 · v2 == v2 · v1
  ASSERT_TRUE(v1.dot(v2) == v2.dot(v1));
}

// 5. Addition, Commutativity, and Element-wise Values
TEST_CASE(VectorAlgebra, AdditionAndCommutativity) {
  V v1 = {F31(3), F31(7), F31(2)};
  V v2 = {F31(4), F31(1), F31(5)};

  V sum1 = v1.add(v2);
  V sum2 = v2.add(v1);

  ASSERT_TRUE(sum1 == sum2);
  ASSERT_TRUE((v1 + v2) == (v2 + v1));

  // Verify element-wise values: [ (3+4)%31, (7+1)%31, (2+5)%31 ] = [7, 8, 7]
  ASSERT_EQUALS(sum1[0].value(), 7);
  ASSERT_EQUALS(sum1[1].value(), 8);
  ASSERT_EQUALS(sum1[2].value(), 7);
}

// 6. Scalar Multiplication and Operator * Commutativity
TEST_CASE(VectorAlgebra, ScalarMultiplication) {
  V v1 = {F31(3), F31(7), F31(2)};
  F31 scalar(3);
  V scaled = v1.scale(scalar);

  // [3*3, 7*3, 2*3] = [9, 21, 6] mod 31
  ASSERT_EQUALS(scaled[0].value(), 9);
  ASSERT_EQUALS(scaled[1].value(), 21);
  ASSERT_EQUALS(scaled[2].value(), 6);

  // Operator * commutativity: v * scalar == scalar * v == scaled
  ASSERT_TRUE((v1 * scalar) == (scalar * v1));
  ASSERT_TRUE((v1 * scalar) == scaled);
}

// 7. Subtraction and Negation
TEST_CASE(VectorAlgebra, SubtractionAndNegation) {
  V v1 = {F31(3), F31(7), F31(2)};
  V diff = v1 - v1;
  V zero_vec(3, F31::zero());

  ASSERT_TRUE(diff == zero_vec);

  V neg_v1 = -v1;
  ASSERT_TRUE((v1 + neg_v1) == zero_vec);
}

// 8. Dimension Mismatch Error Handling for Dot and Add
TEST_CASE(VectorErrors, DimensionMismatch) {
  V v1 = {F31(3), F31(7), F31(2)};
  V short_vec = {F31(1), F31(2)};

  ASSERT_THROWS(v1.dot(short_vec), lasc::VectorDimensionError);
  ASSERT_THROWS(v1.add(short_vec), lasc::VectorDimensionError);
}

// 9. Modular Reduction under F_7 Field
TEST_CASE(VectorAlgebra, ModularWrapF7) {
  using F7 = lasc::FieldElement<7>;

  // Same vectors over F_7:
  // [3, 7, 2] mod 7 = [3, 0, 2]
  // [4, 1, 5] mod 7 = [4, 1, 5]
  lasc::Vector<F7> v1 = {F7(3), F7(7), F7(2)};
  lasc::Vector<F7> v2 = {F7(4), F7(1), F7(5)};

  ASSERT_EQUALS(v1[0].value(), 3);
  ASSERT_EQUALS(v1[1].value(), 0); // 7 mod 7 = 0
  ASSERT_EQUALS(v1[2].value(), 2);

  // Dot product mod 7: 3*4 + 0*1 + 2*5 = 22 = 1 mod 7
  F7 dot_f7 = v1.dot(v2);
  ASSERT_EQUALS(dot_f7.value(), 1);
}

// 10. Matrix-Vector Multiplication Interoperability & Error Checking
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

int main() {
    return lasc::test::TestRegistry::instance().run_all();
}

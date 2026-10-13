#include <cassert>
#include <iostream>
#include "../include/lasc/field_element.hpp"
#include "../include/lasc/matrix.hpp"
#include "../include/lasc/vector.hpp"

void test_vector_basic_operations() {
  using F31 = lasc::FieldElement<31>;

  // 1. Initializer list construction
  lasc::Vector<F31> v1 = {F31(3), F31(7), F31(2)};
  lasc::Vector<F31> v2 = {F31(4), F31(1), F31(5)};

  assert(v1.size() == 3);
  assert(v2.size() == 3);
  assert(!v1.empty());

  // Element access
  assert(v1[0].value() == 3);
  assert(v1[1].value() == 7);
  assert(v1[2].value() == 2);
  assert(v1.at(0).value() == 3);

  // Out of bounds throws std::out_of_range
  bool caught_oob = false;
  try {
    v1.at(3);
  } catch (const std::out_of_range&) {
    caught_oob = true;
  }
  assert(caught_oob);

  // 2. Hand-computed Dot Product Example from Todo.md:
  // [3, 7, 2] · [4, 1, 5]
  // 3*4 + 7*1 + 2*5 = 12 + 7 + 10 = 29 mod 31
  F31 dot_res = v1.dot(v2);
  assert(dot_res.value() == 29);

  // Dot product is commutative: v1 · v2 == v2 · v1
  assert(v1.dot(v2) == v2.dot(v1));

  // 3. Addition is commutative: a.add(b) == b.add(a)
  lasc::Vector<F31> sum1 = v1.add(v2);
  lasc::Vector<F31> sum2 = v2.add(v1);
  assert(sum1 == sum2);
  assert(v1 + v2 == v2 + v1);

  // Verify element-wise values: [ (3+4)%31, (7+1)%31, (2+5)%31 ] = [7, 8, 7]
  assert(sum1[0].value() == 7);
  assert(sum1[1].value() == 8);
  assert(sum1[2].value() == 7);

  // 4. Immutability check: original vectors unchanged after add/scale/dot
  assert(v1[0].value() == 3 && v1[1].value() == 7 && v1[2].value() == 2);
  assert(v2[0].value() == 4 && v2[1].value() == 1 && v2[2].value() == 5);

  // 5. Scalar multiplication
  F31 scalar(3);
  lasc::Vector<F31> scaled = v1.scale(scalar);
  // [3*3, 7*3, 2*3] = [9, 21, 6] mod 31
  assert(scaled[0].value() == 9);
  assert(scaled[1].value() == 21);
  assert(scaled[2].value() == 6);

  // Operator * commutativity: v * scalar == scalar * v
  assert(v1 * scalar == scalar * v1);
  assert(v1 * scalar == scaled);

  // 6. Subtraction and Negation
  lasc::Vector<F31> diff = v1 - v1;
  lasc::Vector<F31> zero_vec(3, F31::zero());
  assert(diff == zero_vec);

  lasc::Vector<F31> neg_v1 = -v1;
  assert(v1 + neg_v1 == zero_vec);

  // 7. Dimension mismatch error on dot() and add()
  lasc::Vector<F31> short_vec = {F31(1), F31(2)};
  bool caught_dim_dot = false;
  try {
    v1.dot(short_vec);
  } catch (const lasc::VectorDimensionError&) {
    caught_dim_dot = true;
  }
  assert(caught_dim_dot);

  bool caught_dim_add = false;
  try {
    v1.add(short_vec);
  } catch (const lasc::VectorDimensionError&) {
    caught_dim_add = true;
  }
  assert(caught_dim_add);
}

void test_vector_field7_modular_wrap() {
  using F7 = lasc::FieldElement<7>;

  // Same vectors over F_7:
  // [3, 7, 2] mod 7 = [3, 0, 2]
  // [4, 1, 5] mod 7 = [4, 1, 5]
  lasc::Vector<F7> v1 = {F7(3), F7(7), F7(2)};
  lasc::Vector<F7> v2 = {F7(4), F7(1), F7(5)};

  assert(v1[0].value() == 3);
  assert(v1[1].value() == 0); // 7 mod 7 = 0
  assert(v1[2].value() == 2);

  // Dot product mod 7:
  // 3*4 + 0*1 + 2*5 = 12 + 0 + 10 = 22 = 1 mod 7
  // Notice 29 mod 7 is also 1!
  F7 dot_f7 = v1.dot(v2);
  assert(dot_f7.value() == 1);
}

void test_matrix_vector_multiplication() {
  using F7 = lasc::FieldElement<7>;

  // 2x3 Matrix:
  // [ [1, 2, 3],
  //   [4, 5, 6] ]
  std::vector<std::vector<F7>> grid = {
    {F7(1), F7(2), F7(3)},
    {F7(4), F7(5), F7(6)}
  };
  lasc::Matrix<F7> mat(grid);

  // 3x1 Vector: [ 2, 1, 3 ]
  lasc::Vector<F7> vec = {F7(2), F7(1), F7(3)};

  // Row 0: 1*2 + 2*1 + 3*3 = 2 + 2 + 9 = 13 = 6 mod 7
  // Row 1: 4*2 + 5*1 + 6*3 = 8 + 5 + 18 = 31 = 3 mod 7
  lasc::Vector<F7> res = mat * vec;

  assert(res.size() == 2);
  assert(res[0].value() == 6);
  assert(res[1].value() == 3);

  // Incompatible dimensions check
  lasc::Vector<F7> bad_vec = {F7(1), F7(2)};
  bool caught_mv_dim = false;
  try {
    lasc::Vector<F7> bad_res = mat * bad_vec;
    (void)bad_res;
  } catch (const lasc::VectorDimensionError&) {
    caught_mv_dim = true;
  }
  assert(caught_mv_dim);
}

int main() {
  std::cout << "Running Vector tests...\n";

  test_vector_basic_operations();
  std::cout << "  [PASS] Vector basic ops, hand-computed dot product (p=31), commutativity, immutability\n";

  test_vector_field7_modular_wrap();
  std::cout << "  [PASS] Vector dot product modular reduction under F_7\n";

  test_matrix_vector_multiplication();
  std::cout << "  [PASS] Matrix-Vector multiplication interoperability\n";

  std::cout << "All Vector tests passed successfully!\n";
  return 0;
}

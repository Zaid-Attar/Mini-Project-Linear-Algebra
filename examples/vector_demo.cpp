#include <iostream>
#include "../include/lasc/field_element.hpp"
#include "../include/lasc/matrix.hpp"
#include "../include/lasc/vector.hpp"

int main() {
  std::cout << "========================================\n";
  std::cout << "    Vector Demo (Finite Field F_31)     \n";
  std::cout << "========================================\n\n";

  using F31 = lasc::FieldElement<31>;

  // Initialize test vectors directly in code (from Todo.md specification)
  lasc::Vector<F31> a = {F31(3), F31(7), F31(2)};
  lasc::Vector<F31> b = {F31(4), F31(1), F31(5)};
  F31 scalar(3);

  std::cout << "Field modulus: " << F31::modulus() << "\n";
  std::cout << "Vector a: " << a << "\n";
  std::cout << "Vector b: " << b << "\n";
  std::cout << "Scalar:   " << scalar << "\n\n";

  std::cout << "Addition (a + b mod 31):              " << (a + b) << "\n";
  std::cout << "Subtraction (a - b mod 31):           " << (a - b) << "\n";
  std::cout << "Scalar Multiplication (3 * a mod 31): " << (scalar * a) << "\n";
  std::cout << "Negation (-a mod 31):                 " << (-a) << "\n\n";

  // Dot product
  F31 dot_ab = a.dot(b);
  std::cout << "Dot Product: [3, 7, 2] · [4, 1, 5] mod 31 = " << dot_ab << "\n";
  std::cout << "Verification: (3*4 + 7*1 + 2*5) = 12 + 7 + 10 = 29 mod 31\n\n";

  // Matrix-Vector Multiplication demo with Swayam's Matrix
  std::cout << "Matrix-Vector Multiplication (M * a mod 31):\n";
  std::vector<std::vector<F31>> grid = {
    {F31(1), F31(2), F31(3)},
    {F31(4), F31(5), F31(6)}
  };
  lasc::Matrix<F31> M(grid);
  std::cout << "Matrix M (2x3):\n" << M;
  std::cout << "M * a = " << (M * a) << "\n\n";

  // Exception demonstration for dimension mismatch
  std::cout << "Handling dimension mismatch error:\n";
  lasc::Vector<F31> mismatched = {F31(1), F31(2)};
  try {
    a.dot(mismatched);
  } catch (const lasc::VectorDimensionError& e) {
    std::cout << "  Successfully caught expected error: " << e.what() << "\n";
  }

  return 0;
}

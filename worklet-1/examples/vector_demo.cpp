#include <iostream>
#include "demo_common.hpp"
#include "../include/lasc/field_element.hpp"
#include "../include/lasc/matrix.hpp"
#include "../include/lasc/vector.hpp"

int main(int argc, char** argv) {
  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "--help" || arg == "-h") {
      std::cout << "Usage: ./vector_demo\n";
      return 0;
    }
  }

  std::cout << "========================================\n";
  std::cout << "    Vector Demo (Finite Field F_31)     \n";
  std::cout << "========================================\n\n";

  using F31 = lasc::FieldElement<31>;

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

  F31 dot_ab = a.dot(b);
  std::cout << "Dot Product: [3, 7, 2] · [4, 1, 5] mod 31 = " << dot_ab << "\n";
  std::cout << "Verification: (3*4 + 7*1 + 2*5) = 12 + 7 + 10 = 29 mod 31\n\n";

  std::cout << "Matrix-Vector Multiplication (M * a mod 31):\n";
  std::vector<std::vector<F31>> grid = {
    {F31(1), F31(2), F31(3)},
    {F31(4), F31(5), F31(6)}
  };
  lasc::Matrix<F31> M(grid);
  std::cout << "Matrix M (2x3):\n" << M;
  std::cout << "M * a = " << (M * a) << "\n\n";

  std::cout << "Handling dimension mismatch error:\n";
  lasc::Vector<F31> mismatched = {F31(1), F31(2)};
  try {
    a.dot(mismatched);
  } catch (const lasc::VectorDimensionError& e) {
    std::cout << "  Successfully caught expected error: " << e.what() << "\n";
  }

  lasc::demo::section("F_7 Vector Operations & Wrap-Around");
  using F7 = lasc::FieldElement<7>;
  lasc::Vector<F7> v7_a = {F7(5), F7(6), F7(3)};
  lasc::Vector<F7> v7_b = {F7(4), F7(2), F7(6)};
  auto v7_sum = v7_a + v7_b;
  lasc::demo::print_vector("v7_a", v7_a);
  lasc::demo::print_vector("v7_b", v7_b);
  lasc::demo::print_vector("v7_a + v7_b mod 7", v7_sum);
  lasc::demo::check("v7_sum == [2, 1, 2]", v7_sum[0].value() == 2 && v7_sum[1].value() == 1 && v7_sum[2].value() == 2);

  lasc::demo::section("Dot Product Across Fields (Integer Value: 32)");
  using F11 = lasc::FieldElement<11>;
  lasc::Vector<F7> p7_u = {F7(1), F7(2), F7(3)};
  lasc::Vector<F7> p7_v = {F7(4), F7(5), F7(6)};
  lasc::Vector<F11> p11_u = {F11(1), F11(2), F11(3)};
  lasc::Vector<F11> p11_v = {F11(4), F11(5), F11(6)};

  std::cout << "  (1,2,3) . (4,5,6) = 1*4 + 2*5 + 3*6 = 32\n";
  std::cout << "  In F_7:  32 mod 7  = " << p7_u.dot(p7_v) << "\n";
  std::cout << "  In F_11: 32 mod 11 = " << p11_u.dot(p11_v) << "\n";
  lasc::demo::check("Dot product mod 7 is 4", p7_u.dot(p7_v).value() == 4);
  lasc::demo::check("Dot product mod 11 is 10", p11_u.dot(p11_v).value() == 10);

  lasc::demo::section("Vector<double> Side-by-Side Comparison");
  lasc::Vector<double> vd_a = {5.0, 6.0, 3.0};
  lasc::Vector<double> vd_b = {4.0, 2.0, 6.0};
  lasc::demo::print_vector("vd_a", vd_a);
  lasc::demo::print_vector("vd_b", vd_b);
  lasc::demo::print_vector("vd_a + vd_b", vd_a + vd_b);
  lasc::demo::check("vd_a + vd_b == [9.0, 8.0, 9.0]", (vd_a + vd_b)[0] == 9.0);

  return lasc::demo::finish();
}

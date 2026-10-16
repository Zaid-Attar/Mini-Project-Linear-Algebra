#include <iostream>
#include <vector>
#include "demo_common.hpp"
#include "../tests/test_support.hpp"
#include "../include/lasc/field_element.hpp"
#include "../include/lasc/matrix.hpp"
#include "../include/lasc/vector.hpp"

int main(int argc, char** argv) {
  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "--help" || arg == "-h") {
      std::cout << "Usage: ./pipeline_demo\n";
      return 0;
    }
  }

  lasc::demo::banner("LASC Worklet-1 End-to-End Architectural Pipeline Walkthrough");

  // Step 1: Field Arithmetic
  lasc::demo::section("Step 1: Finite Field Arithmetic (F_11)");
  using F11 = lasc::FieldElement<11>;
  F11 f2(2), f3(3);
  F11 sum_f = f2 + f3;
  F11 prod_f = f2 * f3;
  F11 inv2 = f2.inverse();

  lasc::demo::kv("2 + 3 mod 11", sum_f.value());
  lasc::demo::kv("2 * 3 mod 11", prod_f.value());
  lasc::demo::kv("2^-1 mod 11", inv2.value());

  lasc::demo::check("Field addition 2 + 3 == 5 mod 11", sum_f.value() == 5);
  lasc::demo::check("Field multiplication 2 * 3 == 6 mod 11", prod_f.value() == 6);
  lasc::demo::check("Field inverse 2^-1 == 6 mod 11", inv2.value() == 6);

  // Step 2: Vector Algebra
  lasc::demo::section("Step 2: Vector Algebra over F_11");
  lasc::Vector<F11> x = {F11(7), F11(8)};
  lasc::Vector<F11> y = {F11(3), F11(4)};
  auto v_sum = x + y;
  auto dot_xy = x.dot(y);

  lasc::demo::print_vector("x", x);
  lasc::demo::print_vector("y", y);
  lasc::demo::print_vector("x + y mod 11", v_sum);
  std::cout << "  x . y mod 11 = " << dot_xy << "\n";

  lasc::demo::check("Vector addition (7,8) + (3,4) == (10,1)", v_sum[0].value() == 10 && v_sum[1].value() == 1);
  lasc::demo::check("Vector dot product 7*3 + 8*4 == 9 mod 11", dot_xy.value() == 9);

  // Step 3: Matrix System
  lasc::demo::section("Step 3: Linear System Evaluation A * x = b in F_11");
  lasc::Matrix<F11> A = {{{F11(2), F11(3)}, {F11(1), F11(4)}}};
  lasc::demo::print_matrix("A", A);
  auto b = A * x;
  lasc::demo::print_vector("b = A * x", b);

  lasc::demo::check("Matrix-vector product b[0] == 5", b[0].value() == 5);
  lasc::demo::check("Matrix-vector product b[1] == 6", b[1].value() == 6);

  // Step 4: 64x64 System over 2^61 - 1
  lasc::demo::section("Step 4: Scaled 64x64 Linear System over Mersenne Prime F_{2^61 - 1}");
  constexpr uint64_t P = 2305843009213693951ULL;
  auto rng = lasc::test::make_test_rng();
  constexpr size_t N = 64;

  auto big_A = lasc::test::random_matrix<P>(N, N, rng);
  auto big_x = lasc::test::random_vector<P>(N, rng);
  auto big_b = big_A * big_x;

  // Cross-check against oracle
  auto raw_A = lasc::test::from_lasc<P>(big_A);
  auto raw_x = lasc::test::from_lasc<P>(big_x.to_col_matrix());
  auto exp_b = lasc::test::ref_matmul(raw_A, raw_x, P);

  bool all_match = true;
  for (size_t i = 0; i < N; ++i) {
    if (big_b[i].value() != exp_b[i][0]) {
      all_match = false;
      break;
    }
  }
  lasc::demo::check("64x64 linear transformation matches oracle over 2^61 - 1", all_match);

  // Step 5: Road Map & Closing Note
  lasc::demo::section("Step 5: Architectural Continuity Roadmap");
  std::cout << "  - Worklet 1: Core abstractions verified (FieldElement, Vector, Matrix).\n";
  std::cout << "  - Worklet 2: Gaussian Elimination, Determinants, Inversion, Strassen.\n";
  std::cout << "  - Worklet 3: Shamir Secret Sharing, MPC, Secure Matrix Products.\n";

  return lasc::demo::finish();
}

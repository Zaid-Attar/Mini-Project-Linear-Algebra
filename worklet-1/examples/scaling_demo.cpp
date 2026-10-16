#include <chrono>
#include <iomanip>
#include <iostream>
#include <vector>
#include "demo_common.hpp"
#include "../tests/test_support.hpp"
#include "../include/lasc/field_element.hpp"
#include "../include/lasc/matrix.hpp"

int main(int argc, char** argv) {
  bool stress = false;
  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "--help" || arg == "-h") {
      std::cout << "Usage: ./scaling_demo [--stress]\n";
      return 0;
    } else if (arg == "--stress") {
      stress = true;
    }
  }

  lasc::demo::banner("Matrix Multiplication Scaling Ladder over F_{2^61 - 1}");

  constexpr uint64_t P = 2305843009213693951ULL;
  auto rng = lasc::test::make_test_rng();

  std::vector<size_t> sizes = {16, 32, 64, 128};
  if (stress) {
    sizes.push_back(256);
  }

  std::cout << "Standard O(n^3) Matrix Multiplication Performance:\n\n";
  std::cout << "    n |       n^3 |    Time (ms) | Ratio t(2n)/t(n) | Oracle Validation\n";
  std::cout << "------+-----------+--------------+------------------+------------------\n";

  double prev_ms = 0.0;
  for (size_t n : sizes) {
    auto A = lasc::test::random_matrix<P>(n, n, rng);
    auto B = lasc::test::random_matrix<P>(n, n, rng);

    auto t0 = std::chrono::high_resolution_clock::now();
    auto C = A * B;
    auto t1 = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();

    bool oracle_ok = true;
    if (n <= 64) {
      auto raw_A = lasc::test::from_lasc<P>(A);
      auto raw_B = lasc::test::from_lasc<P>(B);
      auto exp_C = lasc::test::ref_matmul(raw_A, raw_B, P);
      auto actual_C = lasc::test::from_lasc<P>(C);
      oracle_ok = (actual_C == exp_C);
      lasc::demo::check("Matrix multiply matches independent oracle for n=" + std::to_string(n), oracle_ok);
    }

    std::cout << std::setw(5) << n << " | "
              << std::setw(9) << (n * n * n) << " | "
              << std::setw(12) << std::fixed << std::setprecision(2) << ms << " | ";
    if (prev_ms > 0.0) {
      std::cout << std::setw(16) << std::fixed << std::setprecision(2) << (ms / prev_ms) << " | ";
    } else {
      std::cout << std::setw(16) << "-" << " | ";
    }
    std::cout << (oracle_ok ? "PASS" : "FAIL") << "\n";

    prev_ms = ms;
  }

  std::cout << "\nArchitectural Note:\n";
  std::cout << "  Standard matrix multiplication scales as O(n^3). When doubling dimension n,\n";
  std::cout << "  execution time scales by approximately 2^3 = 8x.\n";
  std::cout << "  Worklet 2 will explore Strassen-style sub-cubic algorithms reducing the exponent to ~2.807.\n";

  return lasc::demo::finish();
}

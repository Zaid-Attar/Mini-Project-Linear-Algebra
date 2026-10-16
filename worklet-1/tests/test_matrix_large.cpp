#include "test_framework.hpp"
#include "test_support.hpp"
#include "../include/lasc/field_element.hpp"
#include "../include/lasc/matrix.hpp"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <vector>

std::vector<size_t> get_matrix_ladder() {
  if (lasc::test::env_flag("LASC_TEST_STRESS")) {
    return {1, 2, 3, 4, 5, 8, 10, 16, 31, 32, 33, 64, 100, 128, 200, 256};
  }
  return {1, 2, 3, 4, 5, 8, 10, 16, 31, 32, 33, 64, 100, 128};
}

template <uint64_t P>
void check_mxl01(lasc::test::Rng& rng) {
  using F = lasc::FieldElement<P>;
  auto ladder = get_matrix_ladder();

  for (size_t n : ladder) {
    auto A = lasc::test::random_matrix<P>(n, n, rng);
    auto B = lasc::test::random_matrix<P>(n, n, rng);

    // Identity matrix
    lasc::Matrix<F> I(n, n);
    for (size_t i = 0; i < n; ++i) I(i, i) = F(1);

    // Zero matrix
    lasc::Matrix<F> Z(n, n);

    // Identity and zero axioms
    ASSERT_TRUE(A * I == A);
    ASSERT_TRUE(I * A == A);
    ASSERT_TRUE(A * Z == Z);

    // Transpose of product
    ASSERT_TRUE((A * B).transpose() == B.transpose() * A.transpose());

    // Addition commutativity & double transpose
    ASSERT_TRUE(A + B == B + A);
    ASSERT_TRUE(A.transpose().transpose() == A);

    // Verify against ref_matmul for sizes <= 32
    if (n <= 32) {
      auto raw_A = lasc::test::from_lasc<P>(A);
      auto raw_B = lasc::test::from_lasc<P>(B);
      auto exp_C = lasc::test::ref_matmul(raw_A, raw_B, P);
      auto actual_C = lasc::test::from_lasc<P>(A * B);
      ASSERT_TRUE(actual_C == exp_C);
    }
  }
}

TEST_CASE(MXL01_SquareLadder_TierS) {
  auto rng = lasc::test::make_test_rng();
  check_mxl01<7>(rng);
  check_mxl01<998244353ULL>(rng);
  check_mxl01<2147483647ULL>(rng);
}

TEST_CASE(MXL01_SquareLadder_TierL) {
  auto rng = lasc::test::make_test_rng();
  check_mxl01<2305843009213693951ULL>(rng);
  check_mxl01<9223372036854775783ULL>(rng);
}

template <uint64_t P>
void check_mxl02(lasc::test::Rng& rng) {
  std::vector<std::pair<size_t, size_t>> shapes = {
      {1, 100}, {100, 1}, {3, 7}, {50, 20}, {64, 1}, {7, 1}
  };
  std::vector<std::pair<size_t, size_t>> other_shapes = {
      {100, 1}, {1, 100}, {7, 2}, {20, 70}, {1, 64}, {1, 7}
  };

  for (size_t s = 0; s < shapes.size(); ++s) {
    size_t m = shapes[s].first;
    size_t k = shapes[s].second;
    size_t p = other_shapes[s].second;

    auto A = lasc::test::random_matrix<P>(m, k, rng);
    auto B = lasc::test::random_matrix<P>(k, p, rng);
    auto C = A * B;

    ASSERT_EQUALS(C.rows(), m);
    ASSERT_EQUALS(C.cols(), p);

    auto raw_A = lasc::test::from_lasc<P>(A);
    auto raw_B = lasc::test::from_lasc<P>(B);
    auto exp_C = lasc::test::ref_matmul(raw_A, raw_B, P);
    auto actual_C = lasc::test::from_lasc<P>(C);
    ASSERT_TRUE(actual_C == exp_C);
  }
}

TEST_CASE(MXL02_Rectangular_MatrixMultiplication) {
  auto rng = lasc::test::make_test_rng();
  check_mxl02<7>(rng);
  check_mxl02<998244353ULL>(rng);
  check_mxl02<2305843009213693951ULL>(rng);
}

TEST_CASE(MXL03_Associativity_LargeMatrix) {
  auto rng = lasc::test::make_test_rng();
  constexpr size_t N = 32;
  auto A = lasc::test::random_matrix<998244353ULL>(N, N, rng);
  auto B = lasc::test::random_matrix<998244353ULL>(N, N, rng);
  auto C = lasc::test::random_matrix<998244353ULL>(N, N, rng);

  ASSERT_TRUE((A * B) * C == A * (B * C));
}

template <uint64_t P>
void check_mxl04_closed_form(uint64_t k, uint64_t expected_val) {
  using F = lasc::FieldElement<P>;
  size_t m = 5, n = 6;
  lasc::Matrix<F> ones_mk(m, k);
  for (size_t i = 0; i < m; ++i)
    for (size_t j = 0; j < k; ++j) ones_mk(i, j) = F(1);

  lasc::Matrix<F> ones_kn(k, n);
  for (size_t i = 0; i < k; ++i)
    for (size_t j = 0; j < n; ++j) ones_kn(i, j) = F(1);

  auto res = ones_mk * ones_kn;
  for (size_t i = 0; i < m; ++i) {
    for (size_t j = 0; j < n; ++j) {
      ASSERT_EQUALS(res(i, j).value(), expected_val);
    }
  }

  // All-(P-1)
  lasc::Matrix<F> max_mk(m, k);
  for (size_t i = 0; i < m; ++i)
    for (size_t j = 0; j < k; ++j) max_mk(i, j) = F(P - 1);

  lasc::Matrix<F> max_kn(k, n);
  for (size_t i = 0; i < k; ++i)
    for (size_t j = 0; j < n; ++j) max_kn(i, j) = F(P - 1);

  auto res_max = max_mk * max_kn;
  for (size_t i = 0; i < m; ++i) {
    for (size_t j = 0; j < n; ++j) {
      ASSERT_EQUALS(res_max(i, j).value(), expected_val);
    }
  }
}

TEST_CASE(MXL04_ClosedForm_AllOnesAndAllMax) {
  check_mxl04_closed_form<7>(100, 2);                      // 100 mod 7 = 2
  check_mxl04_closed_form<998244353ULL>(100, 100);
  check_mxl04_closed_form<2305843009213693951ULL>(100, 100);
}

TEST_CASE(MXL05_TransposeLarge_Shapes) {
  auto rng = lasc::test::make_test_rng();

  for (auto [r, c] : std::vector<std::pair<size_t, size_t>>{
           {100, 37}, {37, 100}, {128, 128}, {1, 1000}}) {
    auto A = lasc::test::random_matrix<7>(r, c, rng);
    auto AT = A.transpose();
    ASSERT_EQUALS(AT.rows(), c);
    ASSERT_EQUALS(AT.cols(), r);
    ASSERT_TRUE(AT.transpose() == A);
  }
}

TEST_CASE(MXL06_ScalingReport_TimingLadder) {
  auto rng = lasc::test::make_test_rng();

  std::cout << "\nMatrix Multiplication Scaling Ladder over F_{2^61 - 1}:\n";
  std::cout << "    n |       n^3 |    Time (ms) | Ratio t(2n)/t(n)\n";
  std::cout << "------+-----------+--------------+-----------------\n";

  std::vector<size_t> sizes = {16, 32, 64, 128};
  if (lasc::test::env_flag("LASC_TEST_STRESS")) {
    sizes.push_back(256);
  }

  double prev_ms = 0.0;
  for (size_t n : sizes) {
    auto A = lasc::test::random_matrix<2305843009213693951ULL>(n, n, rng);
    auto B = lasc::test::random_matrix<2305843009213693951ULL>(n, n, rng);

    auto t0 = std::chrono::high_resolution_clock::now();
    auto C = A * B;
    (void)C;
    auto t1 = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();

    std::cout << std::setw(5) << n << " | "
              << std::setw(9) << (n * n * n) << " | "
              << std::setw(12) << std::fixed << std::setprecision(2) << ms << " | ";
    if (prev_ms > 0.0) {
      std::cout << std::setw(15) << std::fixed << std::setprecision(2) << (ms / prev_ms) << "\n";
    } else {
      std::cout << std::setw(15) << "-" << "\n";
    }
    prev_ms = ms;
  }
}

TEST_CASE(MXL07_ExtremeValues_SparseAndAllMax) {
  using F61 = lasc::FieldElement<2305843009213693951ULL>;
  lasc::Matrix<F61> max61(64, 64);
  for (size_t i = 0; i < 64; ++i)
    for (size_t j = 0; j < 64; ++j) max61(i, j) = F61(2305843009213693950ULL);

  auto res61 = max61 * max61;
  for (size_t i = 0; i < 64; ++i) {
    for (size_t j = 0; j < 64; ++j) {
      ASSERT_EQUALS(res61(i, j).value(), 64);
    }
  }

  using F63 = lasc::FieldElement<9223372036854775783ULL>;
  lasc::Matrix<F63> max63(64, 64);
  for (size_t i = 0; i < 64; ++i)
    for (size_t j = 0; j < 64; ++j) max63(i, j) = F63(9223372036854775782ULL);

  auto res63 = max63 * max63;
  for (size_t i = 0; i < 64; ++i) {
    for (size_t j = 0; j < 64; ++j) {
      ASSERT_EQUALS(res63(i, j).value(), 64);
    }
  }
}

int main(int argc, char** argv) {
  return lasc::test::TestRegistry::instance().run_all(argc, argv);
}

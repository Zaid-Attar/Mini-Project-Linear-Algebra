#include "test_framework.hpp"
#include "test_support.hpp"
#include "../include/lasc/field_element.hpp"
#include "../include/lasc/matrix.hpp"
#include "../include/lasc/vector.hpp"

#include <vector>

TEST_CASE(IX01_WorkedExample_F11System) {
  using F11 = lasc::FieldElement<11>;
  // Check inverse calculations
  ASSERT_EQUALS(F11(2).inverse().value(), 6);
  ASSERT_EQUALS(F11(8).inverse().value(), 7);

  // A = [[2, 3], [1, 4]], x = (7, 8)
  lasc::Matrix<F11> A = {{{F11(2), F11(3)}, {F11(1), F11(4)}}};
  lasc::Vector<F11> x = {F11(7), F11(8)};

  lasc::Vector<F11> b = A * x;
  ASSERT_EQUALS(b.size(), 2);
  ASSERT_EQUALS(b[0].value(), 5);
  ASSERT_EQUALS(b[1].value(), 6);

  // Verify that x solves A * x = b by substitution
  ASSERT_EQUALS((A(0, 0) * x[0] + A(0, 1) * x[1]).value(), b[0].value());
  ASSERT_EQUALS((A(1, 0) * x[0] + A(1, 1) * x[1]).value(), b[1].value());
}

TEST_CASE(IX02_DotVsMatrix_Equivalence) {
  using F7 = lasc::FieldElement<7>;
  auto rng = lasc::test::make_test_rng();

  for (size_t n : {1, 3, 10, 50}) {
    auto u = lasc::test::random_vector<7>(n, rng);
    auto v = lasc::test::random_vector<7>(n, rng);

    F7 dot_val = u.dot(v);
    auto u_row = u.to_row_matrix();
    auto v_col = v.to_col_matrix();
    auto mat_prod = u_row * v_col;

    ASSERT_EQUALS(mat_prod.rows(), 1);
    ASSERT_EQUALS(mat_prod.cols(), 1);
    ASSERT_EQUALS(mat_prod(0, 0).value(), dot_val.value());
  }
}

TEST_CASE(IX03_MatVecPipeline_LargePrime64x64) {
  auto rng = lasc::test::make_test_rng();
  constexpr size_t N = 64;

  auto A = lasc::test::random_matrix<2305843009213693951ULL>(N, N, rng);
  auto x = lasc::test::random_vector<2305843009213693951ULL>(N, rng);

  // A * x via Matrix-Vector operator
  auto Ax = A * x;
  ASSERT_EQUALS(Ax.size(), N);

  // A * x_col via Matrix-Matrix multiplication
  auto x_col = x.to_col_matrix();
  auto Ax_mat = A * x_col;
  ASSERT_EQUALS(Ax_mat.rows(), N);
  ASSERT_EQUALS(Ax_mat.cols(), 1);

  for (size_t i = 0; i < N; ++i) {
    ASSERT_EQUALS(Ax[i].value(), Ax_mat(i, 0).value());
  }

  // Cross-check against independent oracle
  auto raw_A = lasc::test::from_lasc<2305843009213693951ULL>(A);
  auto raw_x = lasc::test::from_lasc<2305843009213693951ULL>(x_col);
  auto exp_Ax = lasc::test::ref_matmul(raw_A, raw_x, 2305843009213693951ULL);

  for (size_t i = 0; i < N; ++i) {
    ASSERT_EQUALS(Ax[i].value(), exp_Ax[i][0]);
  }
}

TEST_CASE(IX04_IncludeOrder_Verification) {
  // Verifies that Vector and Matrix can be constructed and operated upon cleanly
  lasc::FieldElement<7> f(3);
  lasc::Vector<lasc::FieldElement<7>> v = {f, f};
  lasc::Matrix<lasc::FieldElement<7>> m(2, 2);
  ASSERT_EQUALS((m * v).size(), 2);
}

int main(int argc, char** argv) {
  return lasc::test::TestRegistry::instance().run_all(argc, argv);
}

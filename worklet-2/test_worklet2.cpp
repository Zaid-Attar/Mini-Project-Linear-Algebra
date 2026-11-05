#include <chrono>
#include <cstddef>
#include <exception>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "lasc/determinant.hpp"
#include "lasc/gaussian.hpp"
#include "lasc/inverse.hpp"
#include "lasc/rank.hpp"
#include "lasc/solve.hpp"

namespace {
using FE = lasc::FieldElement<997>;
using Mat = lasc::Matrix<FE>;
using Vec = lasc::Vector<FE>;

int tests_passed = 0;
int tests_failed = 0;

Mat make_matrix(std::initializer_list<std::initializer_list<long long>> values) {
    std::vector<std::vector<FE>> grid;
    grid.reserve(values.size());
    for (const auto& row : values) {
        std::vector<FE> converted;
        converted.reserve(row.size());
        for (long long value : row) converted.emplace_back(static_cast<int>(value));
        grid.push_back(std::move(converted));
    }
    return Mat(grid);
}

#define TEST_CASE(name) void name()
#define FAIL_TEST(message) do { \
    std::cerr << "      Assertion failed: " << message << " (" << __FILE__ \
              << ":" << __LINE__ << ")\n"; \
    ++tests_failed; return; \
} while (false)
#define ASSERT_TRUE(condition) do { if (!(condition)) FAIL_TEST(#condition); } while (false)
#define ASSERT_FALSE(condition) ASSERT_TRUE(!(condition))
#define ASSERT_EQ(actual, expected) do { \
    const auto& actual_value = (actual); \
    const auto& expected_value = (expected); \
    if (!(actual_value == expected_value)) { \
        std::cerr << "      Expected " << #actual << " == " << #expected \
                  << ", got " << actual_value << " and " << expected_value << "\n"; \
        FAIL_TEST("equality check"); \
    } \
} while (false)
#define ASSERT_MATRIX_EQ(actual, expected) do { \
    if (!((actual) == (expected))) FAIL_TEST(#actual " == " #expected); \
} while (false)
#define ASSERT_THROWS(expression, exception_type) do { \
    bool caught_expected = false; \
    try { (void)(expression); } \
    catch (const exception_type&) { caught_expected = true; } \
    catch (...) {} \
    if (!caught_expected) FAIL_TEST(#expression " throws " #exception_type); \
} while (false)

template <typename Function>
void run_test(const char* id, const char* description, Function function) {
    const int failures_before = tests_failed;
    const auto start = std::chrono::steady_clock::now();
    try {
        function();
    } catch (const std::exception& error) {
        std::cerr << "      Unexpected exception: " << error.what() << '\n';
        ++tests_failed;
    } catch (...) {
        std::cerr << "      Unexpected non-standard exception\n";
        ++tests_failed;
    }
    const auto stop = std::chrono::steady_clock::now();
    const double elapsed_ms = std::chrono::duration<double, std::milli>(stop - start).count();
    if (tests_failed == failures_before) {
        ++tests_passed;
        std::cout << "  [PASS] " << std::left << std::setw(9) << id
                  << " | " << description << " (" << std::fixed
                  << std::setprecision(3) << elapsed_ms << " ms)\n";
    } else {
        std::cout << "  [FAIL] " << std::left << std::setw(9) << id
                  << " | " << description << '\n';
    }
}

// --------------------------------------------------------------------------
// Smoke tests:
// --------------------------------------------------------------------------
TEST_CASE(smoke_actual_algorithms) {
    const Mat a = make_matrix({{1, 2}, {3, 4}});
    ASSERT_EQ(lasc::rank(a), std::size_t(2));
    ASSERT_EQ(lasc::determinant(a), FE(995)); // -2 mod 997
    const Mat inverse = lasc::matrix_inverse(a);
    ASSERT_MATRIX_EQ(a * inverse, Mat({{FE::one(), FE::zero()}, {FE::zero(), FE::one()}}));
}

// --------------------------------------------------------------------------
// Gaussian elimination / RREF
// --------------------------------------------------------------------------
TEST_CASE(gaussian_no_row_swap) {
    const Mat a = make_matrix({{2, 1}, {0, 3}});
    const auto result = lasc::gaussian_elimination(a);
    ASSERT_EQ(result.second, 0);
    ASSERT_EQ(result.first(0, 0), FE(2));
    ASSERT_EQ(result.first(1, 1), FE(3));
}

TEST_CASE(gaussian_requires_row_swap) {
    const Mat a = make_matrix({{0, 4}, {3, 1}});
    const auto result = lasc::gaussian_elimination(a);
    ASSERT_EQ(result.second, 1);
    ASSERT_EQ(result.first(0, 0), FE(3));
    ASSERT_EQ(result.first(1, 1), FE(4));
}

TEST_CASE(gaussian_skips_zero_pivot_column) {
    const Mat a = make_matrix({{0, 2, 5}, {0, 3, 1}, {0, 0, 4}});
    const auto result = lasc::gaussian_elimination(a);
    ASSERT_EQ(result.second, 0);
    ASSERT_EQ(result.first(0, 0), FE(0));
    ASSERT_EQ(result.first(0, 1), FE(2));
}

TEST_CASE(rref_pivots_and_identity) {
    const Mat a = make_matrix({{1, 2}, {3, 4}});
    const auto result = lasc::rref(a);
    ASSERT_EQ(result.second.size(), std::size_t(2));
    ASSERT_EQ(result.second[0], std::size_t(0));
    ASSERT_EQ(result.second[1], std::size_t(1));
    const Mat identity = make_matrix({{1, 0}, {0, 1}});
    ASSERT_MATRIX_EQ(result.first, identity);
}

TEST_CASE(rref_rectangular_matrix) {
    const Mat a = make_matrix({{1, 2, 3}, {0, 1, 4}});
    const auto result = lasc::rref(a);
    ASSERT_EQ(result.second.size(), std::size_t(2));
    ASSERT_EQ(result.first.rows(), std::size_t(2));
    ASSERT_EQ(result.first.cols(), std::size_t(3));
    ASSERT_EQ(result.first(0, 0), FE(1));
    ASSERT_EQ(result.first(1, 1), FE(1));
}

// --------------------------------------------------------------------------
// Rank -rank.hpp
// --------------------------------------------------------------------------
TEST_CASE(rank_full_rank) {
    ASSERT_EQ(lasc::rank(make_matrix({{1, 2}, {3, 4}})), std::size_t(2));
}

TEST_CASE(rank_deficient) {
    ASSERT_EQ(lasc::rank(make_matrix({{1, 2}, {2, 4}})), std::size_t(1));
}

TEST_CASE(rank_zero_matrix) {
    ASSERT_EQ(lasc::rank(make_matrix({{0, 0}, {0, 0}})), std::size_t(0));
}

TEST_CASE(rank_rectangular) {
    ASSERT_EQ(lasc::rank(make_matrix({{1, 2, 3}, {2, 4, 6}})), std::size_t(1));
    ASSERT_EQ(lasc::rank(make_matrix({{1, 0}, {0, 1}, {1, 1}})), std::size_t(2));
}

// --------------------------------------------------------------------------
// Determinant - determinant.hpp
// --------------------------------------------------------------------------
TEST_CASE(determinant_one_by_one) {
    ASSERT_EQ(lasc::determinant(make_matrix({{42}})), FE(42));
}

TEST_CASE(determinant_two_by_two) {
    ASSERT_EQ(lasc::determinant(make_matrix({{1, 2}, {3, 4}})), FE(995));
}

TEST_CASE(determinant_singular) {
    ASSERT_EQ(lasc::determinant(make_matrix({{1, 2}, {2, 4}})), FE(0));
}

TEST_CASE(determinant_row_swap_sign) {
    ASSERT_EQ(lasc::determinant(make_matrix({{0, 1}, {1, 0}})), FE(996));
}

TEST_CASE(determinant_rejects_non_square) {
    const Mat rectangular = make_matrix({{1, 2, 3}, {4, 5, 6}});
    ASSERT_THROWS(lasc::determinant(rectangular), lasc::MatrixDimensionError);
}

// --------------------------------------------------------------------------
// Matrix inverse - inverse.hpp
// --------------------------------------------------------------------------
TEST_CASE(inverse_one_by_one) {
    const Mat a = make_matrix({{5}});
    ASSERT_EQ(lasc::matrix_inverse(a)(0, 0) * FE(5), FE::one());
}

TEST_CASE(inverse_two_by_two_both_sides) {
    const Mat a = make_matrix({{1, 2}, {3, 5}});
    const Mat inverse = lasc::matrix_inverse(a);
    const Mat identity = make_matrix({{1, 0}, {0, 1}});
    ASSERT_MATRIX_EQ(a * inverse, identity);
    ASSERT_MATRIX_EQ(inverse * a, identity);
}

TEST_CASE(inverse_identity) {
    const Mat identity = make_matrix({{1, 0, 0}, {0, 1, 0}, {0, 0, 1}});
    ASSERT_MATRIX_EQ(lasc::matrix_inverse(identity), identity);
}

TEST_CASE(inverse_singular_throws) {
    const Mat singular = make_matrix({{1, 2}, {2, 4}});
    ASSERT_THROWS(lasc::matrix_inverse(singular), lasc::SingularMatrixError);
}

TEST_CASE(inverse_non_square_throws) {
    const Mat rectangular = make_matrix({{1, 2, 3}, {4, 5, 6}});
    ASSERT_THROWS(lasc::matrix_inverse(rectangular), lasc::MatrixDimensionError);
}

// --------------------------------------------------------------------------
// Linear-system solve - solve.hpp (square, unique solutions only).
// --------------------------------------------------------------------------
TEST_CASE(solve_known_unique_solution) {
    const Mat a = make_matrix({{1, 1}, {2, 3}});
    const Vec b{FE(5), FE(13)};
    const Vec x = lasc::solve(a, b);
    ASSERT_EQ(x.size(), std::size_t(2));
    ASSERT_EQ(x[0], FE(2));
    ASSERT_EQ(x[1], FE(3));
    ASSERT_EQ((a * x), b);
}

TEST_CASE(solve_three_by_three) {
    const Mat a = make_matrix({{2, 1, 1}, {1, 3, 2}, {1, 0, 0}});
    const Vec expected{FE(4), FE(1), FE(2)};
    const Vec b = a * expected;
    ASSERT_EQ(lasc::solve(a, b), expected);
}

TEST_CASE(solve_singular_throws) {
    const Mat a = make_matrix({{1, 2}, {2, 4}});
    const Vec b{FE(3), FE(6)};
    ASSERT_THROWS(lasc::solve(a, b), lasc::SingularMatrixError);
}

TEST_CASE(solve_non_square_throws) {
    const Mat a = make_matrix({{1, 2, 3}, {4, 5, 6}});
    const Vec b{FE(1), FE(2)};
    ASSERT_THROWS(lasc::solve(a, b), lasc::MatrixDimensionError);
}

TEST_CASE(solve_vector_dimension_mismatch) {
    const Mat a = make_matrix({{1, 0}, {0, 1}});
    const Vec b{FE(1)};
    ASSERT_THROWS(lasc::solve(a, b), lasc::VectorDimensionError);
}

// --------------------------------------------------------------------------
// FieldElement and container boundary / error tests
// --------------------------------------------------------------------------
TEST_CASE(field_modular_wraparound) {
    ASSERT_EQ(FE(997).value(), std::uint64_t(0));
    ASSERT_EQ(FE(998).value(), std::uint64_t(1));
    ASSERT_EQ(FE(-1).value(), std::uint64_t(996));
}

TEST_CASE(field_inverse_max_element) {
    const FE value(996);
    ASSERT_EQ(value.inverse(), FE(996));
    ASSERT_EQ(value * value.inverse(), FE::one());
}

TEST_CASE(field_division_by_zero) {
    ASSERT_THROWS(FE::one() / FE::zero(), lasc::DivisionByZeroError);
    ASSERT_THROWS(FE::zero().inverse(), lasc::DivisionByZeroError);
}

TEST_CASE(matrix_rejects_zero_dimensions) {
    ASSERT_THROWS(Mat(0, 2), lasc::MatrixDimensionError);
    ASSERT_THROWS(Mat(2, 0), lasc::MatrixDimensionError);
}

TEST_CASE(matrix_rejects_ragged_grid) {
    std::vector<std::vector<FE>> ragged{{FE(1), FE(2)}, {FE(3)}};
    ASSERT_THROWS(Mat(ragged), lasc::MatrixDimensionError);
}

TEST_CASE(matrix_index_out_of_bounds) {
    Mat a = make_matrix({{1, 2}, {3, 4}});
    ASSERT_THROWS(a(2, 0), std::out_of_range);
    ASSERT_THROWS(a(0, 2), std::out_of_range);
}

TEST_CASE(matrix_multiplication_dimension_error) {
    const Mat a = make_matrix({{1, 2, 3}, {4, 5, 6}});
    const Mat b = make_matrix({{1, 2}, {3, 4}});
    ASSERT_THROWS(a * b, lasc::MatrixDimensionError);
}

TEST_CASE(vector_dot_product_and_dimension_error) {
    const Vec a{FE(1), FE(2), FE(3)};
    const Vec b{FE(4), FE(5), FE(6)};
    ASSERT_EQ(a.dot(b), FE(32));
    const Vec short_vector{FE(1)};
    ASSERT_THROWS(a.dot(short_vector), lasc::VectorDimensionError);
}

TEST_CASE(matvec_dimension_error) {
    const Mat a = make_matrix({{1, 2}, {3, 4}});
    const Vec b{FE(1), FE(2), FE(3)};
    ASSERT_THROWS(a * b, lasc::VectorDimensionError);
}

// --------------------------------------------------------------------------
// Mathematical properties
// --------------------------------------------------------------------------
TEST_CASE(invariant_determinant_product) {
    const Mat a = make_matrix({{2, 3}, {5, 7}});
    const Mat b = make_matrix({{11, 13}, {17, 19}});
    ASSERT_EQ(lasc::determinant(a * b), lasc::determinant(a) * lasc::determinant(b));
}

TEST_CASE(invariant_determinant_transpose) {
    const Mat a = make_matrix({{15, 23, 31}, {42, 53, 64}, {75, 86, 97}});
    ASSERT_EQ(lasc::determinant(a), lasc::determinant(a.transpose()));
}

TEST_CASE(invariant_rref_idempotence) {
    const Mat a = make_matrix({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}});
    const Mat once = lasc::rref(a).first;
    const Mat twice = lasc::rref(once).first;
    ASSERT_MATRIX_EQ(once, twice);
}

TEST_CASE(invariant_rank_equals_pivot_count) {
    const Mat a = make_matrix({{1, 2, 3}, {2, 4, 6}, {1, 1, 1}});
    ASSERT_EQ(lasc::rank(a), lasc::rref(a).second.size());
}

} // namespace

int main() {
    std::cout << "\n--- SMOKE TESTS ---\n";
    run_test("SMK-01", "Actual library entry points compile and execute", smoke_actual_algorithms);

    std::cout << "\n--- GAUSSIAN ELIMINATION / RREF ---\n";
    run_test("GP-01", "Gaussian elimination without row swap", gaussian_no_row_swap);
    run_test("GP-02", "Gaussian elimination with row swap", gaussian_requires_row_swap);
    run_test("GP-03", "Gaussian elimination skips zero pivot column", gaussian_skips_zero_pivot_column);
    run_test("RREF-01", "RREF and pivot-column reporting", rref_pivots_and_identity);
    run_test("RREF-02", "RREF on rectangular matrix", rref_rectangular_matrix);

    std::cout << "\n--- RANK ---\n";
    run_test("RK-01", "Full-rank square matrix", rank_full_rank);
    run_test("RK-02", "Rank-deficient matrix", rank_deficient);
    run_test("RK-03", "Zero matrix rank", rank_zero_matrix);
    run_test("RK-04", "Rectangular matrix rank", rank_rectangular);

    std::cout << "\n--- DETERMINANT ---\n";
    run_test("DET-01", "1x1 determinant", determinant_one_by_one);
    run_test("DET-02", "2x2 determinant modulo 997", determinant_two_by_two);
    run_test("DET-03", "Singular matrix determinant", determinant_singular);
    run_test("DET-04", "Row-swap determinant sign", determinant_row_swap_sign);
    run_test("DET-05", "Non-square determinant rejected", determinant_rejects_non_square);

    std::cout << "\n--- MATRIX INVERSE ---\n";
    run_test("INV-01", "1x1 matrix inverse", inverse_one_by_one);
    run_test("INV-02", "A*A^-1 and A^-1*A equal identity", inverse_two_by_two_both_sides);
    run_test("INV-03", "Identity matrix is its own inverse", inverse_identity);
    run_test("INV-04", "Singular matrix inverse rejected", inverse_singular_throws);
    run_test("INV-05", "Non-square inverse rejected", inverse_non_square_throws);

    std::cout << "\n--- LINEAR SYSTEM SOLVER ---\n";
    run_test("SYS-01", "Known unique 2x2 solution", solve_known_unique_solution);
    run_test("SYS-02", "Known unique 3x3 solution", solve_three_by_three);
    run_test("SYS-03", "Singular coefficient matrix rejected", solve_singular_throws);
    run_test("SYS-04", "Non-square coefficient matrix rejected", solve_non_square_throws);
    run_test("SYS-05", "Matrix/vector dimension mismatch rejected", solve_vector_dimension_mismatch);

    std::cout << "\n--- FIELD / MATRIX / VECTOR BOUNDARIES ---\n";
    run_test("BVA-01", "Modulo wraparound and negative normalization", field_modular_wraparound);
    run_test("BVA-02", "Inverse of maximum canonical field element", field_inverse_max_element);
    run_test("BVA-03", "Division and inverse of zero rejected", field_division_by_zero);
    run_test("BVA-04", "Zero matrix dimensions rejected", matrix_rejects_zero_dimensions);
    run_test("BVA-05", "Ragged matrix initialization rejected", matrix_rejects_ragged_grid);
    run_test("BVA-06", "Matrix index bounds checked", matrix_index_out_of_bounds);
    run_test("BVA-07", "Incompatible matrix multiplication rejected", matrix_multiplication_dimension_error);
    run_test("BVA-08", "Vector dot-product dimensions checked", vector_dot_product_and_dimension_error);
    run_test("BVA-09", "Matrix-vector dimensions checked", matvec_dimension_error);

    std::cout << "\n--- MATHEMATICAL INVARIANTS / CROSS-ALGORITHM CHECKS ---\n";
    run_test("PROP-01", "det(AB) = det(A)det(B)", invariant_determinant_product);
    run_test("PROP-02", "det(A) = det(A transpose)", invariant_determinant_transpose);
    run_test("PROP-03", "RREF is idempotent", invariant_rref_idempotence);
    run_test("PROP-04", "Rank equals number of RREF pivots", invariant_rank_equals_pivot_count);

    std::cout << "\n===============================================================\n";
    std::cout << "TEST SUMMARY\n";
    std::cout << "  Passed: " << tests_passed << '\n';
    std::cout << "  Failed: " << tests_failed << '\n';
    std::cout << "  Total : " << (tests_passed + tests_failed) << '\n';
    std::cout << "===============================================================\n";
    return tests_failed == 0 ? 0 : 1;
}

#include <sstream>
#include <string>
#include <vector>

#include "lasc/determinant.hpp"
#include "lasc/gaussian.hpp"
#include "lasc/inverse.hpp"
#include "lasc/rank.hpp"
#include "lasc/solve.hpp"
#include "test_cli.hpp"

using Field = lasc::FieldElement<7>;

template <typename T>
std::string matrix_input(const std::string& name, const lasc::Matrix<T>& matrix) {
  std::ostringstream out;
  out << name << " (" << matrix.rows() << 'x' << matrix.cols() << "):\n"
      << matrix;
  return out.str();
}

template <typename T>
std::string matrix_and_vector_input(const lasc::Matrix<T>& matrix,
                                    const lasc::Vector<T>& vector) {
  std::ostringstream out;
  out << matrix_input("A", matrix) << "b:\n" << vector;
  return out.str();
}

int main() {
  using test_cli::TestCase;
  std::vector<TestCase> cases;

  cases.push_back({"2x2 determinant", [] {
    lasc::Matrix<Field> matrix({{Field(3), Field(1)}, {Field(1), Field(2)}});
    const Field actual = lasc::determinant(matrix);
    return test_cli::report("Determinant of a 2x2 matrix", matrix_input("A", matrix),
                            Field(5), actual, actual == Field(5));
  }});

  cases.push_back({"1x1 determinant", [] {
    lasc::Matrix<Field> matrix({{Field(4)}});
    const Field actual = lasc::determinant(matrix);
    return test_cli::report("Determinant of a 1x1 matrix", matrix_input("A", matrix),
                            Field(4), actual, actual == Field(4));
  }});

  cases.push_back({"Determinant with row swap", [] {
    lasc::Matrix<Field> matrix({{Field(0), Field(1)}, {Field(2), Field(3)}});
    const Field actual = lasc::determinant(matrix);
    return test_cli::report("Determinant sign after pivot row swap",
                            matrix_input("A", matrix), Field(5), actual,
                            actual == Field(5));
  }});

  cases.push_back({"Singular determinant", [] {
    lasc::Matrix<Field> matrix({{Field(1), Field(2)}, {Field(2), Field(4)}});
    const Field actual = lasc::determinant(matrix);
    return test_cli::report("Singular matrix determinant", matrix_input("A", matrix),
                            Field(0), actual, actual == Field(0));
  }});

  cases.push_back({"Determinant rejects non-square matrix", [] {
    lasc::Matrix<Field> matrix({{Field(1), Field(2), Field(3)},
                                {Field(4), Field(5), Field(6)}});
    std::string actual;
    const bool passed = test_cli::expect_exception<lasc::MatrixDimensionError>(
        [&] { (void)lasc::determinant(matrix); }, actual);
    return test_cli::report("Non-square determinant validation",
                            matrix_input("A", matrix),
                            "MatrixDimensionError", actual, passed);
  }});

  cases.push_back({"RREF skips leading zero columns", [] {
    lasc::Matrix<Field> matrix({{Field(0), Field(1), Field(2)},
                                {Field(0), Field(2), Field(4)},
                                {Field(0), Field(0), Field(0)}});
    auto result = lasc::rref(matrix);
    lasc::Matrix<Field> expected({{Field(0), Field(1), Field(2)},
                                  {Field(0), Field(0), Field(0)},
                                  {Field(0), Field(0), Field(0)}});
    const bool passed = result.first == expected && result.second.size() == 1 &&
                        result.second[0] == 1;
    std::ostringstream actual;
    actual << result.first << "Pivot columns: [";
    for (std::size_t i = 0; i < result.second.size(); ++i) {
      actual << (i ? ", " : "") << result.second[i];
    }
    actual << ']';
    return test_cli::report("RREF with leading zero column", matrix_input("A", matrix),
                            "[0 1 2]\n[0 0 0]\n[0 0 0]\nPivot columns: [1]",
                            actual.str(), passed);
  }});

  cases.push_back({"RREF of all-zero matrix", [] {
    lasc::Matrix<Field> matrix({{Field(0), Field(0)}, {Field(0), Field(0)}});
    auto result = lasc::rref(matrix);
    const bool passed = result.first == matrix && result.second.empty();
    std::ostringstream actual;
    actual << result.first << "Pivot columns: " << result.second.size();
    return test_cli::report("All-zero matrix RREF", matrix_input("A", matrix),
                            "A unchanged; no pivot columns", actual.str(), passed);
  }});

  cases.push_back({"Gaussian elimination row swap", [] {
    lasc::Matrix<Field> matrix({{Field(0), Field(1)}, {Field(2), Field(3)}});
    auto result = lasc::gaussian_elimination(matrix);
    const bool passed = result.second == 1 && result.first(0, 0) == Field(2) &&
                        result.first(0, 1) == Field(3) && result.first(1, 0) == Field(0);
    std::ostringstream actual;
    actual << "Upper-triangular result:\n" << result.first
           << "Row swaps: " << result.second;
    return test_cli::report("Gaussian elimination pivot swap",
                            matrix_input("A", matrix),
                            "One row swap; first row begins [2, 3]",
                            actual.str(), passed);
  }});

  cases.push_back({"Inverse of identity and 1x1 matrices", [] {
    lasc::Matrix<Field> identity({{Field(1), Field(0)}, {Field(0), Field(1)}});
    lasc::Matrix<Field> single({{Field(4)}});
    const auto identity_inverse = lasc::matrix_inverse(identity);
    const auto single_inverse = lasc::matrix_inverse(single);
    const bool passed = identity_inverse == identity &&
                        single_inverse(0, 0) == Field(2);
    std::ostringstream input;
    input << matrix_input("Identity", identity) << matrix_input("1x1 matrix", single);
    std::ostringstream actual;
    actual << "Identity inverse:\n" << identity_inverse
           << "1x1 inverse:\n" << single_inverse;
    return test_cli::report("Inverse edge cases", input.str(),
                            "Identity unchanged; inverse([[4]]) = [[2]] over F_7",
                            actual.str(), passed);
  }});

  cases.push_back({"Inverse verifies A times inverse is identity", [] {
    lasc::Matrix<Field> matrix({{Field(1), Field(3)}, {Field(2), Field(5)}});
    const auto inverse = lasc::matrix_inverse(matrix);
    const auto product = matrix * inverse;
    lasc::Matrix<Field> identity({{Field(1), Field(0)}, {Field(0), Field(1)}});
    const bool passed = product == identity;
    std::ostringstream actual;
    actual << "A^-1:\n" << inverse << "A * A^-1:\n" << product;
    return test_cli::report("Matrix inverse multiplication check",
                            matrix_input("A", matrix), "A * A^-1 = I", actual.str(), passed);
  }});

  cases.push_back({"Inverse rejects singular matrix", [] {
    lasc::Matrix<Field> matrix({{Field(1), Field(2)}, {Field(2), Field(4)}});
    std::string actual;
    const bool passed = test_cli::expect_exception<lasc::SingularMatrixError>(
        [&] { (void)lasc::matrix_inverse(matrix); }, actual);
    return test_cli::report("Singular inverse validation", matrix_input("A", matrix),
                            "SingularMatrixError", actual, passed);
  }});

  cases.push_back({"Inverse rejects non-square matrix", [] {
    lasc::Matrix<Field> matrix({{Field(1), Field(2), Field(3)},
                                {Field(4), Field(5), Field(6)}});
    std::string actual;
    const bool passed = test_cli::expect_exception<lasc::MatrixDimensionError>(
        [&] { (void)lasc::matrix_inverse(matrix); }, actual);
    return test_cli::report("Non-square inverse validation",
                            matrix_input("A", matrix),
                            "MatrixDimensionError", actual, passed);
  }});

  cases.push_back({"Solve a unique 2x2 system", [] {
    lasc::Matrix<Field> matrix({{Field(2), Field(1)}, {Field(1), Field(3)}});
    lasc::Vector<Field> rhs({Field(3), Field(5)});
    lasc::Vector<Field> expected({Field(5), Field(0)});
    const auto actual = lasc::solve(matrix, rhs);
    return test_cli::report("Unique linear-system solution",
                            matrix_and_vector_input(matrix, rhs), expected,
                            actual, actual == expected);
  }});

  cases.push_back({"Solve with a required row swap", [] {
    lasc::Matrix<Field> matrix({{Field(0), Field(1)}, {Field(1), Field(1)}});
    lasc::Vector<Field> rhs({Field(3), Field(4)});
    lasc::Vector<Field> expected({Field(1), Field(3)});
    const auto actual = lasc::solve(matrix, rhs);
    return test_cli::report("Solution requiring a pivot row swap",
                            matrix_and_vector_input(matrix, rhs), expected,
                            actual, actual == expected);
  }});

  cases.push_back({"Solve rejects singular system", [] {
    lasc::Matrix<Field> matrix({{Field(1), Field(2)}, {Field(2), Field(4)}});
    lasc::Vector<Field> rhs({Field(1), Field(2)});
    std::string actual;
    const bool passed = test_cli::expect_exception<lasc::SingularMatrixError>(
        [&] { (void)lasc::solve(matrix, rhs); }, actual);
    return test_cli::report("Singular system validation",
                            matrix_and_vector_input(matrix, rhs),
                            "SingularMatrixError", actual, passed);
  }});

  cases.push_back({"Solve rejects mismatched vector size", [] {
    lasc::Matrix<Field> matrix({{Field(1), Field(0)}, {Field(0), Field(1)}});
    lasc::Vector<Field> rhs({Field(1)});
    std::string actual;
    const bool passed = test_cli::expect_exception<lasc::VectorDimensionError>(
        [&] { (void)lasc::solve(matrix, rhs); }, actual);
    return test_cli::report("Matrix/vector dimension validation",
                            matrix_and_vector_input(matrix, rhs),
                            "VectorDimensionError", actual, passed);
  }});

  cases.push_back({"Solve rejects non-square matrix", [] {
    lasc::Matrix<Field> matrix({{Field(1), Field(2), Field(3)},
                                {Field(4), Field(5), Field(6)}});
    lasc::Vector<Field> rhs({Field(1), Field(2)});
    std::string actual;
    const bool passed = test_cli::expect_exception<lasc::MatrixDimensionError>(
        [&] { (void)lasc::solve(matrix, rhs); }, actual);
    return test_cli::report("Non-square system validation",
                            matrix_and_vector_input(matrix, rhs),
                            "MatrixDimensionError", actual, passed);
  }});

  return test_cli::run_menu("Worklet 2 — Linear Algebra Test Console", cases);
}
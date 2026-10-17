#ifndef LASC_SOLVE_HPP_
#define LASC_SOLVE_HPP_

#include <cstddef>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "lasc/field_element.hpp"
#include "lasc/matrix.hpp"
#include "lasc/vector.hpp"
#include "gaussian.hpp"

namespace lasc {

#ifndef LASC_SINGULAR_MATRIX_ERROR_DEFINED_
#define LASC_SINGULAR_MATRIX_ERROR_DEFINED_
class SingularMatrixError : public std::runtime_error {
 public:
  explicit SingularMatrixError(const std::string& msg = "Matrix is singular")
      : std::runtime_error(msg) {}
};
#endif

template <typename T>
Vector<T> solve(const Matrix<T>& A, const Vector<T>& b) {
  if (!A.is_square()) {
    throw MatrixDimensionError(
        "Matrix A must be square to solve uniquely, got shape " +
        std::to_string(A.rows()) + "x" + std::to_string(A.cols()));
  }
  if (A.rows() != b.size()) {
    throw VectorDimensionError(
        "Dimension mismatch between matrix A (" +
        std::to_string(A.rows()) + "x" +
        std::to_string(A.cols()) + ") and vector b (len=" +
        std::to_string(b.size()) + ")");
  }

  const std::size_t n = A.rows();

  std::vector<std::vector<T>> g(n, std::vector<T>(n + 1));
  for (std::size_t r = 0; r < n; ++r) {
    for (std::size_t c = 0; c < n; ++c) {
      g[r][c] = A(r, c);
    }
    g[r][n] = b[r];
  }

  Matrix<T> augmented(g);
  auto rref_res = rref(augmented);
  const auto& reduced = rref_res.first;
  const auto& pivots = rref_res.second;

  if (pivots.size() < n) {
    throw SingularMatrixError(
        "Matrix A is singular and has no unique solution.");
  }

  for (std::size_t i = 0; i < n; ++i) {
    if (pivots[i] != i) {
      throw SingularMatrixError(
          "Matrix A is singular and has no unique solution.");
    }
  }

  std::vector<T> x;
  x.reserve(n);
  for (std::size_t i = 0; i < n; ++i) {
    x.push_back(reduced(i, n));
  }

  return Vector<T>(std::move(x));
}

}
#endif

#ifndef LASC_SOLVE_HPP_
#define LASC_SOLVE_HPP_

// Solves linear systems Ax = b over a finite field F_p.
// Method: Gauss-Jordan elimination on the augmented matrix [A | b], using
// modular inverses for pivots (no floating point). O(n^3) field operations.

#include <cstddef>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "field_element.hpp"
#include "matrix.hpp"
#include "vector.hpp"

namespace lasc {

// Thrown when A is singular, so Ax = b has no unique solution.
#ifndef LASC_SINGULAR_MATRIX_ERROR_DEFINED_
#define LASC_SINGULAR_MATRIX_ERROR_DEFINED_
class SingularMatrixError : public std::runtime_error {
 public:
  explicit SingularMatrixError(const std::string& msg = "Matrix is singular")
      : std::runtime_error(msg) {}
};
#endif

// solves Ax = b for square A and returns the unique solution x.
template <typename T>
Vector<T> solve(const Matrix<T>& A, const Vector<T>& b) {
  if (!A.is_square()) {
    throw MatrixDimensionError(
        "Matrix A must be square to solve uniquely, got shape " +
        std::to_string(A.rows()) + "x" + std::to_string(A.cols()));
  }
  if (A.rows() != b.size()) {
    throw VectorDimensionError(
        "Dimension mismatch between matrix A (" + std::to_string(A.rows()) + "x" +
        std::to_string(A.cols()) + ") and vector b (len=" + std::to_string(b.size()) + ")");
  }

  const std::size_t n = A.rows();

  std::vector<std::vector<T>> g(n, std::vector<T>(n + 1));
  for (std::size_t r = 0; r < n; ++r) {
    for (std::size_t c = 0; c < n; ++c) g[r][c] = A(r, c);
    g[r][n] = b[r];
  }

  std::size_t rank_A = 0;
  std::size_t row = 0;

  for (std::size_t col = 0; col < n && row < n; ++col) {
    std::size_t pivot = n;
    for (std::size_t i = row; i < n; ++i) {
      if (!g[i][col].is_zero()) {
        pivot = i;
        break;
      }
    }
    if (pivot == n) continue;

    if (pivot != row) std::swap(g[row], g[pivot]);

    const T lead_inv = g[row][col].inverse();
    for (std::size_t j = col; j <= n; ++j) {
      g[row][j] = g[row][j] * lead_inv;
    }

    for (std::size_t i = 0; i < n; ++i) {
      if (i == row || g[i][col].is_zero()) continue;
      const T factor = g[i][col];
      for (std::size_t j = col; j <= n; ++j) {
        g[i][j] = g[i][j] - factor * g[row][j];
      }
    }

    ++rank_A;
    ++row;
  }

  if (rank_A < n) {
    throw SingularMatrixError(
        "Matrix A is singular (rank=" + std::to_string(rank_A) + " < " +
        std::to_string(n) + ") and has no unique solution.");
  }
  std::vector<T> x;
  x.reserve(n);
  for (std::size_t i = 0; i < n; ++i) x.push_back(g[i][n]);
  return Vector<T>(std::move(x));
}

}

#endif
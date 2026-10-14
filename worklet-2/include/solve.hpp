#ifndef LASC_SOLVE_HPP_
#define LASC_SOLVE_HPP_


#include <cstddef>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include "field_element.hpp"
#include "matrix.hpp"
#include "vector.hpp"

namespace lasc {

#ifndef LASC_SINGULAR_MATRIX_ERROR_DEFINED_
#define LASC_SINGULAR_MATRIX_ERROR_DEFINED_
class SingularMatrixError : public std::runtime_error {
 public:
  explicit SingularMatrixError(const std::string& msg = "Matrix is singular")
      : std::runtime_error(msg) {}
};
#endif

// Solves Ax = b for square A and returns the unique solution x.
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

template <typename T>
std::pair<Matrix<T>, int> gaussian_elimination(const Matrix<T>& A) {
  const std::size_t m = A.rows();
  const std::size_t n = A.cols();
  std::vector<std::vector<T>> grid = detail::to_grid(A);
  int row_swaps = 0;
  std::size_t pivot_row = 0;

  for (std::size_t col = 0; col < n; ++col) {
    if (pivot_row >= m) break;

    // Find a non-zero pivot at or below pivot_row.
    std::size_t candidate = m;  // m means "not found"
    for (std::size_t r = pivot_row; r < m; ++r) {
      if (!grid[r][col].is_zero()) {
        candidate = r;
        break;
      }
    }
    if (candidate == m) continue;  // whole column is zero below pivot_row

    if (candidate != pivot_row) {
      std::swap(grid[pivot_row], grid[candidate]);
      ++row_swaps;
    }

    const T pivot_inv = grid[pivot_row][col].inverse();

    // Eliminate entries below the pivot.
    for (std::size_t r = pivot_row + 1; r < m; ++r) {
      if (grid[r][col].is_zero()) continue;
      const T factor = grid[r][col] * pivot_inv;
      for (std::size_t c = col; c < n; ++c) {
        grid[r][c] = grid[r][c] - factor * grid[pivot_row][c];
      }
    }
    ++pivot_row;
  }

  return {Matrix<T>(grid), row_swaps};
}

// Reduced Row Echelon Form via Gauss-Jordan elimination.
// Returns (rref_matrix, pivot_columns).
// Complexity: O(m * n * min(m, n)) field operations.
template <typename T>
std::pair<Matrix<T>, std::vector<std::size_t>> rref(const Matrix<T>& A) {
  const std::size_t m = A.rows();
  const std::size_t n = A.cols();
  std::vector<std::vector<T>> grid = detail::to_grid(A);
  std::vector<std::size_t> pivot_cols;
  std::size_t r = 0;

  for (std::size_t c = 0; c < n; ++c) {
    if (r >= m) break;

    // Find pivot in column c from row r downwards.
    std::size_t pivot_idx = m;  // m means "not found"
    for (std::size_t i = r; i < m; ++i) {
      if (!grid[i][c].is_zero()) {
        pivot_idx = i;
        break;
      }
    }
    if (pivot_idx == m) continue;

    if (pivot_idx != r) std::swap(grid[r], grid[pivot_idx]);

    // Normalize pivot row so the leading entry is 1.
    const T lead_inv = grid[r][c].inverse();
    for (std::size_t j = c; j < n; ++j) {
      grid[r][j] = grid[r][j] * lead_inv;
    }

    // Eliminate column c in every other row (above and below).
    for (std::size_t i = 0; i < m; ++i) {
      if (i == r || grid[i][c].is_zero()) continue;
      const T factor = grid[i][c];
      for (std::size_t j = c; j < n; ++j) {
        grid[i][j] = grid[i][j] - factor * grid[r][j];
      }
    }

    pivot_cols.push_back(c);
    ++r;
  }

  return {Matrix<T>(grid), pivot_cols};
}


#endif

#ifndef LASC_GAUSS_HPP_
#define LASC_GAUSS_HPP_


#include <cstddef>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "lasc/field_element.hpp"
#include "lasc/matrix.hpp"
#include "lasc/vector.hpp"
#include "utility.hpp"

namespace lasc {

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

}
#endif

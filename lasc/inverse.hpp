#ifndef LASC_INVERSE_HPP_
#define LASC_INVERSE_HPP_

#include <cstddef>
#include <string>
#include <stdexcept>
#include <utility>
#include <vector>

#include "field_element.hpp"
#include "matrix.hpp"
#include "utility.hpp"
#include "vector.hpp"
#include "gaussian.hpp"

namespace lasc {




template <typename T>
Matrix<T> matrix_inverse(const Matrix<T>& A) {
  if (!A.is_square()) {
    throw MatrixDimensionError(
        "Only square matrices can be inverted, got shape " +
        std::to_string(A.rows()) + "x" + std::to_string(A.cols()));
  }

  const std::size_t n = A.rows();

  std::vector<std::vector<T>> aug(n, std::vector<T>(2 * n, T::zero()));
  for (std::size_t r = 0; r < n; ++r) {
    for (std::size_t c = 0; c < n; ++c) aug[r][c] = A(r, c);
    aug[r][n + r] = T::one();
  }

  auto result = rref(Matrix<T>(aug));
  const Matrix<T>& reduced = result.first;

  if (!detail::pivots_are_full(result.second, n)) {
    throw SingularMatrixError("Matrix is singular and has no inverse.");
  }

  std::vector<std::vector<T>> inv(n, std::vector<T>(n));
  for (std::size_t r = 0; r < n; ++r) {
    for (std::size_t c = 0; c < n; ++c) inv[r][c] = reduced(r, n + c);
  }
  return Matrix<T>(inv);
}

}

#endif 

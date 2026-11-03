#ifndef LASC_DETERMINANT_HPP_
#define LASC_DETERMINANT_HPP_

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
T determinant(const Matrix<T>& A) {
  if (!A.is_square()) {
    throw MatrixDimensionError(
        "Determinant is only defined for square matrices, got shape " +
        std::to_string(A.rows()) + "x" + std::to_string(A.cols()));
  }

  const std::size_t n = A.rows();
  auto result = gaussian_elimination(A);
  const Matrix<T>& upper = result.first;

  T det = T::one();
  for (std::size_t i = 0; i < n; ++i) {
    det = det * upper(i, i);
  }
  if (result.second % 2 == 1) det = -det;
  return det;
}

}

#endif 

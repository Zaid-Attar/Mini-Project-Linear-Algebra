#ifndef LASC_RANK_HPP_
#define LASC_RANK_HPP_

#include <cstddef>
#include <utility>
#include <lasc/field_element.hpp>
#include <lasc/matrix.hpp>

namespace lasc {

template <typename T>
std::size_t rank(const Matrix<T>& m) {
  Matrix<T> a = m;          // make a copy, so the original is safe
  std::size_t count = 0;    // number of useful rows found so far

  for (std::size_t col = 0; col < a.cols() && count < a.rows(); ++col) {

    //#1 Find a row with a non-zero number in this column
    std::size_t r = count;
    while (r < a.rows() && a(r, col).is_zero()) {
      ++r;
    }
    if (r == a.rows()) continue;   // none found, go to next column

    //#2 Swap that row to the top
    for (std::size_t j = 0; j < a.cols(); ++j) {
      std::swap(a(r, j), a(count, j));
    }

    //#3 Make the numbers below it zero
    for (std::size_t i = count + 1; i < a.rows(); ++i) {
      T factor = a(i, col) / a(count, col);
      for (std::size_t j = 0; j < a.cols(); ++j) {
        a(i, j) -= factor * a(count, j);
      }
    }

    //#4 We found one useful row
    ++count;
  }

  return count;
}

} 

#endif
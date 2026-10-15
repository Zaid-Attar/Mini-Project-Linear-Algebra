#ifndef LASC_RANK_HPP_
#define LASC_RANK_HPP_

#include <cstddef>

#include "lasc/matrix.hpp"
#include "utility.hpp"   
#include "gaussian.hpp"

namespace lasc {

// rank = number of pivot columns found by rref()
template <typename T>
std::size_t rank(const Matrix<T>& A) {
  return rref(A).second.size();
}

}  // namespace lasc

#endif  // LASC_RANK_HPP_
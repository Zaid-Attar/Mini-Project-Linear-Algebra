#ifndef LASC_SECURE_ADDITION_HPP_
#define LASC_SECURE_ADDITION_HPP_

#include <cstddef>
#include <stdexcept>
#include <vector>

#include "secret_sharing.hpp"

namespace lasc {

// Adds two secrets represented by additive shares without reconstructing
// either input secret.
//
// If a_shares[i] and b_shares[i] belong to the same party, that party adds
// its own shares. The result is another additive sharing of a + b.
//
// The input vectors must use the same number of shares (at least two).
template <std::uint64_t P>
std::vector<FieldElement<P>> secure_add(
    const std::vector<FieldElement<P>>& a_shares,
    const std::vector<FieldElement<P>>& b_shares) {

  if (a_shares.size() < 2 || b_shares.size() < 2) {
    throw std::invalid_argument(
        "Secure addition requires at least two shares per secret");
  }

  if (a_shares.size() != b_shares.size()) {
    throw std::invalid_argument(
        "Secure addition requires the same number of shares");
  }

  std::vector<FieldElement<P>> result;
  result.reserve(a_shares.size());

  for (std::size_t i = 0; i < a_shares.size(); ++i) {
    result.push_back(a_shares[i] + b_shares[i]);
  }

  return result;
}

}  // namespace lasc

#endif  // LASC_SECURE_ADDITION_HPP_

#ifndef LASC_SECRET_SHARING_HPP_
#define LASC_SECRET_SHARING_HPP_

#include <cstddef>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <vector>

#include "field_element.hpp"

namespace lasc {

// Creates additive shares of a secret.
//
// The generated shares satisfy:
//
//     share[0] + share[1] + ... + share[n-1] = secret
//
// in the finite field modulo P.
//
// The first n-1 shares are random. The final share is chosen so that
// the sum of all shares reconstructs the original secret.
template <std::uint64_t P>
std::vector<FieldElement<P>> share(
    const FieldElement<P>& secret,
    std::size_t number_of_shares) {

  if (number_of_shares < 2) {
    throw std::invalid_argument(
        "Number of shares must be at least 2");
  }

  using Field = FieldElement<P>;

  std::vector<Field> shares;
  shares.reserve(number_of_shares);

  std::random_device rd;
  std::mt19937_64 generator(rd());

  std::uniform_int_distribution<std::uint64_t> distribution(
      0, P - 1);

  Field sum = Field::zero();

  // Generate the first n-1 random shares.
  for (std::size_t i = 0; i < number_of_shares - 1; ++i) {
    Field random_share(distribution(generator));

    shares.push_back(random_share);
    sum += random_share;
  }

  // Choose the final share so that the total equals the secret.
  shares.push_back(secret - sum);

  return shares;
}

// Reconstructs a secret by adding all additive shares.
//
//     secret = share[0] + share[1] + ... + share[n-1]
//
// All arithmetic is performed by FieldElement<P>, so the addition
// automatically takes place modulo P.
template <std::uint64_t P>
FieldElement<P> reconstruct(
    const std::vector<FieldElement<P>>& shares) {

  if (shares.empty()) {
    throw std::invalid_argument(
        "Cannot reconstruct a secret from zero shares");
  }

  FieldElement<P> secret = FieldElement<P>::zero();

  for (const auto& current_share : shares) {
    secret += current_share;
  }

  return secret;
}

}  // namespace lasc

#endif  // LASC_SECRET_SHARING_HPP_
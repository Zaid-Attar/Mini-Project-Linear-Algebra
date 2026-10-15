#ifndef LASC_SECRET_SHARING_HPP_
#define LASC_SECRET_SHARING_HPP_

#include <cstddef>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <vector>

#include "field_element.hpp"

namespace lasc {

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

  // Random generator for choosing the first n-1 shares.
  std::random_device rd;
  std::mt19937_64 generator(rd());

  std::uniform_int_distribution<std::uint64_t> distribution(
      0, P - 1);

  // Sum of the randomly generated shares.
  Field sum = Field::zero();

  // Generate first n-1 random shares.
  for (std::size_t i = 0; i < number_of_shares - 1; ++i) {
    Field random_share(distribution(generator));
    shares.push_back(random_share);
    sum += random_share;
  }

  // Final share makes the total equal to the secret.
  shares.push_back(secret - sum);

  return shares;
}

template <std::uint64_t P>
FieldElement<P> reconstruct(
    const std::vector<FieldElement<P>>& shares) {

  if (shares.empty()) {
    throw std::invalid_argument(
        "Cannot reconstruct a secret from zero shares");
  }

  FieldElement<P> secret = FieldElement<P>::zero();

  for (const auto& share : shares) {
    secret += share;
  }

  return secret;
}

}  // namespace lasc

#endif  // LASC_SECRET_SHARING_HPP_
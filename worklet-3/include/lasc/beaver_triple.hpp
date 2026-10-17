#ifndef LASC_BEAVER_TRIPLE_HPP_
#define LASC_BEAVER_TRIPLE_HPP_

#include <cstddef>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <vector>

#include "field_element.hpp"
#include "secret_sharing.hpp"

namespace lasc {

// Represents additive secret shares of a Beaver triple:
//     u = Sum(u_shares), v = Sum(v_shares), w = Sum(w_shares)
// where w = u * v (mod P).
template <std::uint64_t P>
struct BeaverTriple {
  std::vector<FieldElement<P>> u_shares;
  std::vector<FieldElement<P>> v_shares;
  std::vector<FieldElement<P>> w_shares;

  std::size_t number_of_shares() const noexcept {
    return u_shares.size();
  }
};

// Generates a fresh Beaver triple additively shared among n parties.
// Chooses random u and v in GF(P), sets w = u * v mod P, and shares each.
template <std::uint64_t P>
BeaverTriple<P> generate_beaver_triple(std::size_t number_of_shares) {
  if (number_of_shares < 2) {
    throw std::invalid_argument("Number of shares must be at least 2");
  }

  std::random_device rd;
  std::mt19937_64 generator(rd());
  std::uniform_int_distribution<std::uint64_t> distribution(0, P - 1);

  FieldElement<P> u(distribution(generator));
  FieldElement<P> v(distribution(generator));
  FieldElement<P> w = u * v;

  BeaverTriple<P> triple;
  triple.u_shares = share(u, number_of_shares);
  triple.v_shares = share(v, number_of_shares);
  triple.w_shares = share(w, number_of_shares);

  return triple;
}

// Multiplies two shared secrets using Beaver-triple multiplication.
//
// Protocol:
// 1. Each party i locally computes masked differences:
//       d_i = a_i - u_i
//       e_i = b_i - v_i
// 2. The masked values d = Sum(d_i) and e = Sum(e_i) are opened.
//    (Because u and v are random one-time pads, d and e reveal nothing about a or b.)
// 3. Each party i locally computes their share of the product:
//       z_i = w_i + e * u_i + d * v_i  (+ d * e for party 0)
//
// Then Sum(z_i) = a * b (mod P).
template <std::uint64_t P>
std::vector<FieldElement<P>> secure_multiply(
    const std::vector<FieldElement<P>>& a_shares,
    const std::vector<FieldElement<P>>& b_shares,
    const BeaverTriple<P>& triple) {

  const std::size_t n = a_shares.size();
  if (n < 2 || b_shares.size() != n || triple.number_of_shares() != n) {
    throw std::invalid_argument(
        "Mismatched or invalid number of shares in secure_multiply");
  }

  // Open masked values d = a - u and e = b - v
  FieldElement<P> d = FieldElement<P>::zero();
  FieldElement<P> e = FieldElement<P>::zero();

  for (std::size_t i = 0; i < n; ++i) {
    d += (a_shares[i] - triple.u_shares[i]);
    e += (b_shares[i] - triple.v_shares[i]);
  }

  // Parties compute product shares locally
  std::vector<FieldElement<P>> z_shares(n);
  for (std::size_t i = 0; i < n; ++i) {
    z_shares[i] = triple.w_shares[i] + (e * triple.u_shares[i]) + (d * triple.v_shares[i]);
  }
  z_shares[0] += (d * e);

  return z_shares;
}

}  // namespace lasc

#endif  // LASC_BEAVER_TRIPLE_HPP_

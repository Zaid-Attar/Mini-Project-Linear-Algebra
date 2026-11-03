#ifndef LASC_PRIVATE_INNER_PRODUCT_HPP_
#define LASC_PRIVATE_INNER_PRODUCT_HPP_

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

#include "beaver_triple.hpp"
#include "field_element.hpp"
#include "secret_sharing.hpp"
#include "vector.hpp"

namespace lasc {

// Computes additive secret shares of the inner product of two shared vectors.
//
// For each coordinate pair (a_k, b_k):
//   1. A fresh Beaver triple (u, v, w) is generated where w = u * v.
//   2. Masked values d = a_k - u and e = b_k - v are opened.
//   3. Each party computes their share of the coordinate product:
//          z_i = w_i + e * u_i + d * v_i  (+ d * e for party 0)
//   4. Each party locally sums these term shares:
//          s_i = Sum_k (z_i^{(k)})
//
// Returns n shares s_0, s_1, ..., s_{n-1} such that Sum(s_i) = A . B (mod P).
template <std::uint64_t P>
std::vector<FieldElement<P>> private_inner_product_shares(
    const std::vector<Vector<FieldElement<P>>>& va_shares,
    const std::vector<Vector<FieldElement<P>>>& vb_shares) {

  const std::size_t n = va_shares.size();
  if (n < 2 || vb_shares.size() != n) {
    throw std::invalid_argument(
        "Private inner product requires at least two shares and matching party count");
  }

  const std::size_t len = va_shares[0].size();
  for (std::size_t i = 0; i < n; ++i) {
    if (va_shares[i].size() != len || vb_shares[i].size() != len) {
      throw VectorDimensionError(
          "Vector dimension mismatch between shared vectors in private_inner_product");
    }
  }

  // Each party accumulates their term shares locally
  std::vector<FieldElement<P>> accumulator(n, FieldElement<P>::zero());

  for (std::size_t k = 0; k < len; ++k) {
    // Collect shares of coordinate k across all n parties
    std::vector<FieldElement<P>> a_coord_shares(n);
    std::vector<FieldElement<P>> b_coord_shares(n);
    for (std::size_t i = 0; i < n; ++i) {
      a_coord_shares[i] = va_shares[i][k];
      b_coord_shares[i] = vb_shares[i][k];
    }

    // Multiply coordinate shares using a fresh Beaver triple
    BeaverTriple<P> triple = generate_beaver_triple<P>(n);
    std::vector<FieldElement<P>> prod_shares =
        secure_multiply(a_coord_shares, b_coord_shares, triple);

    for (std::size_t i = 0; i < n; ++i) {
      accumulator[i] += prod_shares[i];
    }
  }

  return accumulator;
}

// Computes the inner product of two secret-shared vectors,
// revealing ONLY the final scalar result at the very end.
template <std::uint64_t P>
FieldElement<P> private_inner_product(
    const std::vector<Vector<FieldElement<P>>>& va_shares,
    const std::vector<Vector<FieldElement<P>>>& vb_shares) {

  auto shares = private_inner_product_shares(va_shares, vb_shares);
  return reconstruct(shares);
}

// Overload for element-wise share sets:
// va[k] is the list of n shares for vector coordinate k.
template <std::uint64_t P>
FieldElement<P> private_inner_product(
    const std::vector<std::vector<FieldElement<P>>>& va,
    const std::vector<std::vector<FieldElement<P>>>& vb) {

  if (va.empty() || vb.empty()) {
    throw std::invalid_argument("Vectors cannot be empty in private_inner_product");
  }
  if (va.size() != vb.size()) {
    throw VectorDimensionError("Vector length mismatch in private_inner_product");
  }

  const std::size_t len = va.size();
  const std::size_t n = va[0].size();
  if (n < 2) {
    throw std::invalid_argument("Number of shares must be at least 2");
  }

  // Convert element-wise representation into share-vectors
  std::vector<Vector<FieldElement<P>>> va_shares(n, Vector<FieldElement<P>>(len));
  std::vector<Vector<FieldElement<P>>> vb_shares(n, Vector<FieldElement<P>>(len));

  for (std::size_t k = 0; k < len; ++k) {
    if (va[k].size() != n || vb[k].size() != n) {
      throw std::invalid_argument("Inconsistent share count across vector coordinates");
    }
    for (std::size_t i = 0; i < n; ++i) {
      va_shares[i][k] = va[k][i];
      vb_shares[i][k] = vb[k][i];
    }
  }

  return private_inner_product(va_shares, vb_shares);
}

}  // namespace lasc

#endif  // LASC_PRIVATE_INNER_PRODUCT_HPP_

#ifndef LASC_SECRET_SHARING_HPP_
#define LASC_SECRET_SHARING_HPP_

#include <cstddef>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <vector>

#include "field_element.hpp"
#include "matrix.hpp"
#include "vector.hpp"

namespace lasc {

// ============================================================================
// Scalar Additive Secret Sharing
// ============================================================================

// Creates additive shares of a secret field element.
//
// The generated shares satisfy:
//     share[0] + share[1] + ... + share[n-1] = secret (mod P)
//
// The first n-1 shares are chosen uniformly at random from GF(P).
// The final share is computed so that the sum of all shares reconstructs
// the original secret value.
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
  std::uniform_int_distribution<std::uint64_t> distribution(0, P - 1);

  Field sum = Field::zero();

  // Generate the first n-1 random shares
  for (std::size_t i = 0; i < number_of_shares - 1; ++i) {
    Field random_share(distribution(generator));
    shares.push_back(random_share);
    sum += random_share;
  }

  // The n-th share completes the secret
  shares.push_back(secret - sum);

  return shares;
}

// Reconstructs a scalar secret by adding all shares modulo P.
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

// ============================================================================
// Vector Additive Secret Sharing
// ============================================================================

// Splits a secret vector into n share-vectors.
// Each party receives a vector of the same dimension, where for each coordinate:
//     share_0[k] + share_1[k] + ... + share_{n-1}[k] = secret[k] (mod P)
template <std::uint64_t P>
std::vector<Vector<FieldElement<P>>> share(
    const Vector<FieldElement<P>>& secret,
    std::size_t number_of_shares) {

  if (number_of_shares < 2) {
    throw std::invalid_argument(
        "Number of shares must be at least 2");
  }

  const std::size_t len = secret.size();
  std::vector<Vector<FieldElement<P>>> share_vectors(
      number_of_shares, Vector<FieldElement<P>>(len));

  // Split each coordinate across the n parties
  for (std::size_t j = 0; j < len; ++j) {
    auto elem_shares = share(secret[j], number_of_shares);
    for (std::size_t i = 0; i < number_of_shares; ++i) {
      share_vectors[i][j] = elem_shares[i];
    }
  }

  return share_vectors;
}

// Reconstructs a vector by summing coordinate-wise across all share-vectors.
template <std::uint64_t P>
Vector<FieldElement<P>> reconstruct(
    const std::vector<Vector<FieldElement<P>>>& shares) {

  if (shares.empty()) {
    throw std::invalid_argument(
        "Cannot reconstruct vector from zero shares");
  }

  const std::size_t len = shares[0].size();
  for (std::size_t i = 1; i < shares.size(); ++i) {
    if (shares[i].size() != len) {
      throw VectorDimensionError(
          "All share vectors must have identical dimensions");
    }
  }

  Vector<FieldElement<P>> result(len);
  for (std::size_t j = 0; j < len; ++j) {
    FieldElement<P> sum = FieldElement<P>::zero();
    for (std::size_t i = 0; i < shares.size(); ++i) {
      sum += shares[i][j];
    }
    result[j] = sum;
  }

  return result;
}

// ============================================================================
// Matrix Additive Secret Sharing
// ============================================================================

// Splits a secret matrix into n share-matrices of identical dimensions.
// For every entry (r, c):
//     share_0(r,c) + share_1(r,c) + ... + share_{n-1}(r,c) = secret(r,c) (mod P)
template <std::uint64_t P>
std::vector<Matrix<FieldElement<P>>> share(
    const Matrix<FieldElement<P>>& secret,
    std::size_t number_of_shares) {

  if (number_of_shares < 2) {
    throw std::invalid_argument(
        "Number of shares must be at least 2");
  }

  const std::size_t rows = secret.rows();
  const std::size_t cols = secret.cols();
  std::vector<Matrix<FieldElement<P>>> share_matrices(
      number_of_shares, Matrix<FieldElement<P>>(rows, cols));

  for (std::size_t r = 0; r < rows; ++r) {
    for (std::size_t c = 0; c < cols; ++c) {
      auto elem_shares = share(secret(r, c), number_of_shares);
      for (std::size_t i = 0; i < number_of_shares; ++i) {
        share_matrices[i](r, c) = elem_shares[i];
      }
    }
  }

  return share_matrices;
}

// Reconstructs a matrix by summing element-wise across all share-matrices.
template <std::uint64_t P>
Matrix<FieldElement<P>> reconstruct(
    const std::vector<Matrix<FieldElement<P>>>& shares) {

  if (shares.empty()) {
    throw std::invalid_argument(
        "Cannot reconstruct matrix from zero shares");
  }

  const std::size_t rows = shares[0].rows();
  const std::size_t cols = shares[0].cols();
  for (std::size_t i = 1; i < shares.size(); ++i) {
    if (shares[i].rows() != rows || shares[i].cols() != cols) {
      throw MatrixDimensionError(
          "All share matrices must have identical dimensions");
    }
  }

  Matrix<FieldElement<P>> result(rows, cols);
  for (std::size_t r = 0; r < rows; ++r) {
    for (std::size_t c = 0; c < cols; ++c) {
      FieldElement<P> sum = FieldElement<P>::zero();
      for (std::size_t i = 0; i < shares.size(); ++i) {
        sum += shares[i](r, c);
      }
      result(r, c) = sum;
    }
  }

  return result;
}

}  // namespace lasc

#endif  // LASC_SECRET_SHARING_HPP_
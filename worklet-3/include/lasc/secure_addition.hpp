#ifndef LASC_SECURE_ADDITION_HPP_
#define LASC_SECURE_ADDITION_HPP_

#include <cstddef>
#include <stdexcept>
#include <vector>

#include "secret_sharing.hpp"

namespace lasc {

// ============================================================================
// Scalar Secure Addition
// ============================================================================

// Adds two secrets represented by additive shares without reconstructing
// either input secret.
//
// Because additive sharing is linear, each party i simply adds its own shares:
//     c_i = a_i + b_i (mod P)
//
// Sum of c_i = Sum of (a_i + b_i) = Sum of a_i + Sum of b_i = A + B.
// This requires 0 communication rounds between parties.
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

// ============================================================================
// Vector Secure Addition
// ============================================================================

// Performs share-wise addition of two secret-shared vectors.
// Each party i locally computes:
//     result_shares[i] = a_shares[i] + b_shares[i]
// No communication or intermediate reconstruction is needed.
template <std::uint64_t P>
std::vector<Vector<FieldElement<P>>> secure_add(
    const std::vector<Vector<FieldElement<P>>>& a_shares,
    const std::vector<Vector<FieldElement<P>>>& b_shares) {

  if (a_shares.size() < 2 || b_shares.size() < 2) {
    throw std::invalid_argument(
        "Secure addition requires at least two shares per vector");
  }

  if (a_shares.size() != b_shares.size()) {
    throw std::invalid_argument(
        "Secure addition requires the same number of share vectors");
  }

  const std::size_t len = a_shares[0].size();
  for (std::size_t i = 0; i < a_shares.size(); ++i) {
    if (a_shares[i].size() != len || b_shares[i].size() != len) {
      throw VectorDimensionError(
          "Vector dimension mismatch between shared vectors in secure_add");
    }
  }

  std::vector<Vector<FieldElement<P>>> result;
  result.reserve(a_shares.size());

  for (std::size_t i = 0; i < a_shares.size(); ++i) {
    Vector<FieldElement<P>> party_vec(len);
    for (std::size_t j = 0; j < len; ++j) {
      party_vec[j] = a_shares[i][j] + b_shares[i][j];
    }
    result.push_back(std::move(party_vec));
  }

  return result;
}

// ============================================================================
// Matrix Secure Addition
// ============================================================================

// Performs share-wise addition of two secret-shared matrices.
// Each party i locally computes:
//     result_shares[i] = a_shares[i] + b_shares[i]
template <std::uint64_t P>
std::vector<Matrix<FieldElement<P>>> secure_add(
    const std::vector<Matrix<FieldElement<P>>>& a_shares,
    const std::vector<Matrix<FieldElement<P>>>& b_shares) {

  if (a_shares.size() < 2 || b_shares.size() < 2) {
    throw std::invalid_argument(
        "Secure addition requires at least two shares per matrix");
  }

  if (a_shares.size() != b_shares.size()) {
    throw std::invalid_argument(
        "Secure addition requires the same number of share matrices");
  }

  const std::size_t rows = a_shares[0].rows();
  const std::size_t cols = a_shares[0].cols();

  for (std::size_t i = 0; i < a_shares.size(); ++i) {
    if (a_shares[i].rows() != rows || a_shares[i].cols() != cols ||
        b_shares[i].rows() != rows || b_shares[i].cols() != cols) {
      throw MatrixDimensionError(
          "Matrix dimension mismatch between shared matrices in secure_add");
    }
  }

  std::vector<Matrix<FieldElement<P>>> result;
  result.reserve(a_shares.size());

  for (std::size_t i = 0; i < a_shares.size(); ++i) {
    Matrix<FieldElement<P>> party_mat(rows, cols);
    for (std::size_t r = 0; r < rows; ++r) {
      for (std::size_t c = 0; c < cols; ++c) {
        party_mat(r, c) = a_shares[i](r, c) + b_shares[i](r, c);
      }
    }
    result.push_back(std::move(party_mat));
  }

  return result;
}

}  // namespace lasc

#endif  // LASC_SECURE_ADDITION_HPP_

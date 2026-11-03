#ifndef LASC_PRIVATE_MATRIX_PRODUCT_HPP_
#define LASC_PRIVATE_MATRIX_PRODUCT_HPP_

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

#include "field_element.hpp"
#include "matrix.hpp"
#include "private_inner_product.hpp"
#include "secret_sharing.hpp"
#include "vector.hpp"

namespace lasc {

// Computes additive secret shares of the matrix product C = A * B.
//
// If A is R x K and B is K x C, both secret-shared across n parties,
// the resulting matrix product C is R x C, shared across the same n parties.
//
// For each cell (r, c):
//   1. Row r of A and Column c of B are extracted as shared vectors of length K.
//   2. The Beaver-triple private inner product is computed across parties.
//   3. Each party receives their additive share of cell C(r, c).
template <std::uint64_t P>
std::vector<Matrix<FieldElement<P>>> private_matrix_product_shares(
    const std::vector<Matrix<FieldElement<P>>>& a_shares,
    const std::vector<Matrix<FieldElement<P>>>& b_shares) {

  const std::size_t n = a_shares.size();
  if (n < 2 || b_shares.size() != n) {
    throw std::invalid_argument(
        "Private matrix product requires at least two shares and matching party count");
  }

  const std::size_t r_count = a_shares[0].rows();
  const std::size_t k_count = a_shares[0].cols();
  const std::size_t b_rows  = b_shares[0].rows();
  const std::size_t c_count = b_shares[0].cols();

  if (k_count != b_rows) {
    throw MatrixDimensionError(
        "Inner matrix dimensions must match for multiplication: " +
        std::to_string(k_count) + " != " + std::to_string(b_rows));
  }

  for (std::size_t i = 1; i < n; ++i) {
    if (a_shares[i].rows() != r_count || a_shares[i].cols() != k_count ||
        b_shares[i].rows() != b_rows  || b_shares[i].cols() != c_count) {
      throw MatrixDimensionError(
          "Inconsistent share matrix dimensions in private_matrix_product");
    }
  }

  // Initialize output share-matrices (R x C for each of the n parties)
  std::vector<Matrix<FieldElement<P>>> c_shares(
      n, Matrix<FieldElement<P>>(r_count, c_count));

  // Compute each entry (r, c) via secure row-column inner product
  for (std::size_t r = 0; r < r_count; ++r) {
    for (std::size_t c = 0; c < c_count; ++c) {
      // Build shared row vector for A(r, :)
      std::vector<Vector<FieldElement<P>>> row_shares(
          n, Vector<FieldElement<P>>(k_count));
      for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t k = 0; k < k_count; ++k) {
          row_shares[i][k] = a_shares[i](r, k);
        }
      }

      // Build shared col vector for B(:, c)
      std::vector<Vector<FieldElement<P>>> col_shares(
          n, Vector<FieldElement<P>>(k_count));
      for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t k = 0; k < k_count; ++k) {
          col_shares[i][k] = b_shares[i](k, c);
        }
      }

      // Compute cell shares using Beaver private inner product
      auto cell_shares = private_inner_product_shares(row_shares, col_shares);
      for (std::size_t i = 0; i < n; ++i) {
        c_shares[i](r, c) = cell_shares[i];
      }
    }
  }

  return c_shares;
}

// Computes the private matrix product and reconstructs the plaintext result matrix.
template <std::uint64_t P>
Matrix<FieldElement<P>> private_matrix_product(
    const std::vector<Matrix<FieldElement<P>>>& a_shares,
    const std::vector<Matrix<FieldElement<P>>>& b_shares) {

  auto shares = private_matrix_product_shares(a_shares, b_shares);
  return reconstruct(shares);
}

}  // namespace lasc

#endif  // LASC_PRIVATE_MATRIX_PRODUCT_HPP_

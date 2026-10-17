#ifndef LASC_PRIVATE_MATRIX_PRODUCT_HPP_
#define LASC_PRIVATE_MATRIX_PRODUCT_HPP_

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

#include "field_element.hpp"
#include "matrix.hpp"
#include "private_inner_product.hpp"
#include "secret_sharing.hpp"
#include "vector.hpp"

using namespace std;

namespace lasc {

template <uint64_t P>
vector<Matrix<FieldElement<P>>> private_matrix_product_shares(
    const vector<Matrix<FieldElement<P>>>& a_shares,
    const vector<Matrix<FieldElement<P>>>& b_shares) {

  const size_t n = a_shares.size();
  if (n < 2 || b_shares.size() != n) {
    throw invalid_argument(
        "Private matrix product requires at least two shares and matching party count");
  }

  const size_t r_count = a_shares[0].rows();
  const size_t k_count = a_shares[0].cols();
  const size_t b_rows  = b_shares[0].rows();
  const size_t c_count = b_shares[0].cols();

  if (k_count != b_rows) {
    throw MatrixDimensionError(
        "Inner matrix dimensions must match for multiplication: " +
        to_string(k_count) + " != " + to_string(b_rows));
  }

  for (size_t i = 1; i < n; ++i) {
    if (a_shares[i].rows() != r_count || a_shares[i].cols() != k_count ||
        b_shares[i].rows() != b_rows  || b_shares[i].cols() != c_count) {
      throw MatrixDimensionError(
          "Inconsistent share matrix dimensions in private_matrix_product");
    }
  }

  vector<Matrix<FieldElement<P>>> c_shares(
      n, Matrix<FieldElement<P>>(r_count, c_count));

  for (size_t r = 0; r < r_count; ++r) {
    for (size_t c = 0; c < c_count; ++c) {
      vector<Vector<FieldElement<P>>> row_shares(
          n, Vector<FieldElement<P>>(k_count));
      for (size_t i = 0; i < n; ++i) {
        for (size_t k = 0; k < k_count; ++k) {
          row_shares[i][k] = a_shares[i](r, k);
        }
      }

      vector<Vector<FieldElement<P>>> col_shares(
          n, Vector<FieldElement<P>>(k_count));
      for (size_t i = 0; i < n; ++i) {
        for (size_t k = 0; k < k_count; ++k) {
          col_shares[i][k] = b_shares[i](k, c);
        }
      }

      auto cell_shares = private_inner_product_shares(row_shares, col_shares);
      for (size_t i = 0; i < n; ++i) {
        c_shares[i](r, c) = cell_shares[i];
      }
    }
  }

  return c_shares;
}

template <uint64_t P>
Matrix<FieldElement<P>> private_matrix_product(
    const vector<Matrix<FieldElement<P>>>& a_shares,
    const vector<Matrix<FieldElement<P>>>& b_shares) {

  auto shares = private_matrix_product_shares(a_shares, b_shares);
  return reconstruct(shares);
}

}

#endif

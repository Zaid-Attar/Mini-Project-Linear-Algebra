#ifndef LASC_SECURE_ADDITION_HPP_
#define LASC_SECURE_ADDITION_HPP_

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

#include "secret_sharing.hpp"

using namespace std;

namespace lasc {

template <uint64_t P>
vector<FieldElement<P>> secure_add(
    const vector<FieldElement<P>>& a_shares,
    const vector<FieldElement<P>>& b_shares) {

  if (a_shares.size() < 2 || b_shares.size() < 2) {
    throw invalid_argument(
        "Secure addition requires at least two shares per secret");
  }

  if (a_shares.size() != b_shares.size()) {
    throw invalid_argument(
        "Secure addition requires the same number of shares");
  }

  vector<FieldElement<P>> result;
  result.reserve(a_shares.size());

  for (size_t i = 0; i < a_shares.size(); ++i) {
    result.push_back(a_shares[i] + b_shares[i]);
  }

  return result;
}

template <uint64_t P>
vector<Vector<FieldElement<P>>> secure_add(
    const vector<Vector<FieldElement<P>>>& a_shares,
    const vector<Vector<FieldElement<P>>>& b_shares) {

  if (a_shares.size() < 2 || b_shares.size() < 2) {
    throw invalid_argument(
        "Secure addition requires at least two shares per vector");
  }

  if (a_shares.size() != b_shares.size()) {
    throw invalid_argument(
        "Secure addition requires the same number of share vectors");
  }

  const size_t len = a_shares[0].size();
  for (size_t i = 0; i < a_shares.size(); ++i) {
    if (a_shares[i].size() != len || b_shares[i].size() != len) {
      throw VectorDimensionError(
          "Vector dimension mismatch between shared vectors in secure_add");
    }
  }

  vector<Vector<FieldElement<P>>> result;
  result.reserve(a_shares.size());

  for (size_t i = 0; i < a_shares.size(); ++i) {
    Vector<FieldElement<P>> party_vec(len);
    for (size_t j = 0; j < len; ++j) {
      party_vec[j] = a_shares[i][j] + b_shares[i][j];
    }
    result.push_back(move(party_vec));
  }

  return result;
}

template <uint64_t P>
vector<Matrix<FieldElement<P>>> secure_add(
    const vector<Matrix<FieldElement<P>>>& a_shares,
    const vector<Matrix<FieldElement<P>>>& b_shares) {

  if (a_shares.size() < 2 || b_shares.size() < 2) {
    throw invalid_argument(
        "Secure addition requires at least two shares per matrix");
  }

  if (a_shares.size() != b_shares.size()) {
    throw invalid_argument(
        "Secure addition requires the same number of share matrices");
  }

  const size_t rows = a_shares[0].rows();
  const size_t cols = a_shares[0].cols();

  for (size_t i = 0; i < a_shares.size(); ++i) {
    if (a_shares[i].rows() != rows || a_shares[i].cols() != cols ||
        b_shares[i].rows() != rows || b_shares[i].cols() != cols) {
      throw MatrixDimensionError(
          "Matrix dimension mismatch between shared matrices in secure_add");
    }
  }

  vector<Matrix<FieldElement<P>>> result;
  result.reserve(a_shares.size());

  for (size_t i = 0; i < a_shares.size(); ++i) {
    Matrix<FieldElement<P>> party_mat(rows, cols);
    for (size_t r = 0; r < rows; ++r) {
      for (size_t c = 0; c < cols; ++c) {
        party_mat(r, c) = a_shares[i](r, c) + b_shares[i](r, c);
      }
    }
    result.push_back(move(party_mat));
  }

  return result;
}

}

#endif

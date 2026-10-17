#ifndef LASC_SECRET_SHARING_HPP_
#define LASC_SECRET_SHARING_HPP_

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <vector>

#include "field_element.hpp"
#include "matrix.hpp"
#include "vector.hpp"

using namespace std;

namespace lasc {

template <uint64_t P>
vector<FieldElement<P>> share(
    const FieldElement<P>& secret,
    size_t number_of_shares) {

  if (number_of_shares < 2) {
    throw invalid_argument("Number of shares must be at least 2");
  }

  using Field = FieldElement<P>;

  vector<Field> shares;
  shares.reserve(number_of_shares);

  static mt19937_64 generator(
      static_cast<uint64_t>(chrono::high_resolution_clock::now().time_since_epoch().count()));
  uniform_int_distribution<uint64_t> distribution(0, P - 1);

  Field sum = Field::zero();

  for (size_t i = 0; i < number_of_shares - 1; ++i) {
    Field random_share(distribution(generator));
    shares.push_back(random_share);
    sum += random_share;
  }

  shares.push_back(secret - sum);

  return shares;
}

template <uint64_t P>
FieldElement<P> reconstruct(
    const vector<FieldElement<P>>& shares) {

  if (shares.empty()) {
    throw invalid_argument("Cannot reconstruct a secret from zero shares");
  }

  FieldElement<P> secret = FieldElement<P>::zero();

  for (const auto& current_share : shares) {
    secret += current_share;
  }

  return secret;
}

template <uint64_t P>
vector<Vector<FieldElement<P>>> share(
    const Vector<FieldElement<P>>& secret,
    size_t number_of_shares) {

  if (number_of_shares < 2) {
    throw invalid_argument("Number of shares must be at least 2");
  }

  const size_t len = secret.size();
  vector<Vector<FieldElement<P>>> share_vectors(
      number_of_shares, Vector<FieldElement<P>>(len));

  for (size_t j = 0; j < len; ++j) {
    auto elem_shares = share(secret[j], number_of_shares);
    for (size_t i = 0; i < number_of_shares; ++i) {
      share_vectors[i][j] = elem_shares[i];
    }
  }

  return share_vectors;
}

template <uint64_t P>
Vector<FieldElement<P>> reconstruct(
    const vector<Vector<FieldElement<P>>>& shares) {

  if (shares.empty()) {
    throw invalid_argument("Cannot reconstruct vector from zero shares");
  }

  const size_t len = shares[0].size();
  for (size_t i = 1; i < shares.size(); ++i) {
    if (shares[i].size() != len) {
      throw VectorDimensionError(
          "All share vectors must have identical dimensions");
    }
  }

  Vector<FieldElement<P>> result(len);
  for (size_t j = 0; j < len; ++j) {
    FieldElement<P> sum = FieldElement<P>::zero();
    for (size_t i = 0; i < shares.size(); ++i) {
      sum += shares[i][j];
    }
    result[j] = sum;
  }

  return result;
}

template <uint64_t P>
vector<Matrix<FieldElement<P>>> share(
    const Matrix<FieldElement<P>>& secret,
    size_t number_of_shares) {

  if (number_of_shares < 2) {
    throw invalid_argument("Number of shares must be at least 2");
  }

  const size_t rows = secret.rows();
  const size_t cols = secret.cols();
  vector<Matrix<FieldElement<P>>> share_matrices(
      number_of_shares, Matrix<FieldElement<P>>(rows, cols));

  for (size_t r = 0; r < rows; ++r) {
    for (size_t c = 0; c < cols; ++c) {
      auto elem_shares = share(secret(r, c), number_of_shares);
      for (size_t i = 0; i < number_of_shares; ++i) {
        share_matrices[i](r, c) = elem_shares[i];
      }
    }
  }

  return share_matrices;
}

template <uint64_t P>
Matrix<FieldElement<P>> reconstruct(
    const vector<Matrix<FieldElement<P>>>& shares) {

  if (shares.empty()) {
    throw invalid_argument("Cannot reconstruct matrix from zero shares");
  }

  const size_t rows = shares[0].rows();
  const size_t cols = shares[0].cols();
  for (size_t i = 1; i < shares.size(); ++i) {
    if (shares[i].rows() != rows || shares[i].cols() != cols) {
      throw MatrixDimensionError(
          "All share matrices must have identical dimensions");
    }
  }

  Matrix<FieldElement<P>> result(rows, cols);
  for (size_t r = 0; r < rows; ++r) {
    for (size_t c = 0; c < cols; ++c) {
      FieldElement<P> sum = FieldElement<P>::zero();
      for (size_t i = 0; i < shares.size(); ++i) {
        sum += shares[i](r, c);
      }
      result(r, c) = sum;
    }
  }

  return result;
}

}

#endif
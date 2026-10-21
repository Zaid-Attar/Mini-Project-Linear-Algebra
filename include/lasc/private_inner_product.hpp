#ifndef LASC_PRIVATE_INNER_PRODUCT_HPP_
#define LASC_PRIVATE_INNER_PRODUCT_HPP_

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

#include "field_element.hpp"
#include "secret_sharing.hpp"
#include "vector.hpp"

using namespace std;

namespace lasc {

template <uint64_t P>
vector<FieldElement<P>> private_inner_product_shares(
    const vector<Vector<FieldElement<P>>>& va_shares,
    const vector<Vector<FieldElement<P>>>& vb_shares) {

  const size_t n = va_shares.size();
  if (n < 2 || vb_shares.size() != n) {
    throw invalid_argument(
        "Private inner product requires at least two shares and matching party count");
  }

  const size_t len = va_shares[0].size();
  for (size_t i = 0; i < n; ++i) {
    if (va_shares[i].size() != len || vb_shares[i].size() != len) {
      throw VectorDimensionError(
          "Vector dimension mismatch between shared vectors in private_inner_product");
    }
  }

  vector<FieldElement<P>> result_shares(n, FieldElement<P>::zero());

  for (size_t i = 0; i < n; ++i) {
    for (size_t j = 0; j < n; ++j) {
      FieldElement<P> cross_term = FieldElement<P>::zero();
      for (size_t k = 0; k < len; ++k) {
        cross_term += (va_shares[i][k] * vb_shares[j][k]);
      }
      result_shares[i] += cross_term;
    }
  }

  return result_shares;
}

template <uint64_t P>
FieldElement<P> private_inner_product(
    const vector<Vector<FieldElement<P>>>& va_shares,
    const vector<Vector<FieldElement<P>>>& vb_shares) {

  auto shares = private_inner_product_shares(va_shares, vb_shares);
  return reconstruct(shares);
}

template <uint64_t P>
FieldElement<P> private_inner_product(
    const vector<vector<FieldElement<P>>>& va,
    const vector<vector<FieldElement<P>>>& vb) {

  if (va.empty() || vb.empty()) {
    throw invalid_argument("Vectors cannot be empty in private_inner_product");
  }
  if (va.size() != vb.size()) {
    throw VectorDimensionError("Vector length mismatch in private_inner_product");
  }

  const size_t len = va.size();
  const size_t n = va[0].size();
  if (n < 2) {
    throw invalid_argument("Number of shares must be at least 2");
  }

  vector<Vector<FieldElement<P>>> va_shares(n, Vector<FieldElement<P>>(len));
  vector<Vector<FieldElement<P>>> vb_shares(n, Vector<FieldElement<P>>(len));

  for (size_t k = 0; k < len; ++k) {
    if (va[k].size() != n || vb[k].size() != n) {
      throw invalid_argument("Inconsistent share count across vector coordinates");
    }
    for (size_t i = 0; i < n; ++i) {
      va_shares[i][k] = va[k][i];
      vb_shares[i][k] = vb[k][i];
    }
  }

  return private_inner_product(va_shares, vb_shares);
}

}

#endif

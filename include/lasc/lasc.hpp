#ifndef LASC_WORKLET3_UNIFIED_HPP_
#define LASC_WORKLET3_UNIFIED_HPP_

#include "field_element.hpp"
#include "vector.hpp"
#include "matrix.hpp"

#include "utility.hpp"
#include "gaussian.hpp"
#include "rank.hpp"
#include "determinant.hpp"
#include "inverse.hpp"
#include "solve.hpp"

#include "secret_sharing.hpp"
#include "secure_addition.hpp"
#include "private_inner_product.hpp"
#include "private_matrix_product.hpp"
#include "verify.hpp"

using namespace std;

namespace lasc {

template <uint64_t P>
class SCEngine {
 public:
  static vector<FieldElement<P>> share(
      const FieldElement<P>& secret, size_t n) {
    return lasc::share(secret, n);
  }

  static vector<Vector<FieldElement<P>>> share(
      const Vector<FieldElement<P>>& secret, size_t n) {
    return lasc::share(secret, n);
  }

  static vector<Matrix<FieldElement<P>>> share(
      const Matrix<FieldElement<P>>& secret, size_t n) {
    return lasc::share(secret, n);
  }

  static FieldElement<P> reconstruct(
      const vector<FieldElement<P>>& shares) {
    return lasc::reconstruct(shares);
  }

  static Vector<FieldElement<P>> reconstruct(
      const vector<Vector<FieldElement<P>>>& shares) {
    return lasc::reconstruct(shares);
  }

  static Matrix<FieldElement<P>> reconstruct(
      const vector<Matrix<FieldElement<P>>>& shares) {
    return lasc::reconstruct(shares);
  }

  static vector<FieldElement<P>> secure_add(
      const vector<FieldElement<P>>& sa,
      const vector<FieldElement<P>>& sb) {
    return lasc::secure_add(sa, sb);
  }

  static vector<Vector<FieldElement<P>>> secure_add(
      const vector<Vector<FieldElement<P>>>& sa,
      const vector<Vector<FieldElement<P>>>& sb) {
    return lasc::secure_add(sa, sb);
  }

  static vector<Matrix<FieldElement<P>>> secure_add(
      const vector<Matrix<FieldElement<P>>>& sa,
      const vector<Matrix<FieldElement<P>>>& sb) {
    return lasc::secure_add(sa, sb);
  }

  static FieldElement<P> private_inner_product(
      const vector<Vector<FieldElement<P>>>& va,
      const vector<Vector<FieldElement<P>>>& vb) {
    return lasc::private_inner_product(va, vb);
  }

  static Matrix<FieldElement<P>> private_matrix_product(
      const vector<Matrix<FieldElement<P>>>& A,
      const vector<Matrix<FieldElement<P>>>& B) {
    return lasc::private_matrix_product(A, B);
  }
};

template <uint64_t P>
class Verifier {
 public:
  static bool verify(
      const FieldElement<P>& secure_res,
      const FieldElement<P>& plain_res,
      bool throw_on_mismatch = false,
      const string& label = "") {
    return lasc::verify(secure_res, plain_res, throw_on_mismatch, label);
  }

  static bool verify(
      const Vector<FieldElement<P>>& secure_vec,
      const Vector<FieldElement<P>>& plain_vec,
      bool throw_on_mismatch = false,
      const string& label = "") {
    return lasc::verify(secure_vec, plain_vec, throw_on_mismatch, label);
  }

  static bool verify(
      const Matrix<FieldElement<P>>& secure_mat,
      const Matrix<FieldElement<P>>& plain_mat,
      bool throw_on_mismatch = false,
      const string& label = "") {
    return lasc::verify(secure_mat, plain_mat, throw_on_mismatch, label);
  }
};

}

#endif

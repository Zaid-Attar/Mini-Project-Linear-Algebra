#ifndef LASC_WORKLET3_UNIFIED_HPP_
#define LASC_WORKLET3_UNIFIED_HPP_

// Worklet 1: Core Algebra
#include "field_element.hpp"
#include "vector.hpp"
#include "matrix.hpp"

// Worklet 2: Linear Algebra Algorithms over GF(p)
#include "utility.hpp"
#include "gaussian.hpp"
#include "rank.hpp"
#include "determinant.hpp"
#include "inverse.hpp"
#include "solve.hpp"

// Worklet 3: Secure Computation Primitives
#include "secret_sharing.hpp"
#include "secure_addition.hpp"
#include "beaver_triple.hpp"
#include "private_inner_product.hpp"
#include "private_matrix_product.hpp"
#include "verify.hpp"


namespace lasc {

// High-level API Controller for Secure Computation
template <std::uint64_t P>
class SCEngine {
 public:
  static std::vector<FieldElement<P>> share(
      const FieldElement<P>& secret, std::size_t n) {
    return lasc::share(secret, n);
  }

  static std::vector<Vector<FieldElement<P>>> share(
      const Vector<FieldElement<P>>& secret, std::size_t n) {
    return lasc::share(secret, n);
  }

  static std::vector<Matrix<FieldElement<P>>> share(
      const Matrix<FieldElement<P>>& secret, std::size_t n) {
    return lasc::share(secret, n);
  }

  static FieldElement<P> reconstruct(
      const std::vector<FieldElement<P>>& shares) {
    return lasc::reconstruct(shares);
  }

  static Vector<FieldElement<P>> reconstruct(
      const std::vector<Vector<FieldElement<P>>>& shares) {
    return lasc::reconstruct(shares);
  }

  static Matrix<FieldElement<P>> reconstruct(
      const std::vector<Matrix<FieldElement<P>>>& shares) {
    return lasc::reconstruct(shares);
  }

  static std::vector<FieldElement<P>> secure_add(
      const std::vector<FieldElement<P>>& sa,
      const std::vector<FieldElement<P>>& sb) {
    return lasc::secure_add(sa, sb);
  }

  static std::vector<Vector<FieldElement<P>>> secure_add(
      const std::vector<Vector<FieldElement<P>>>& sa,
      const std::vector<Vector<FieldElement<P>>>& sb) {
    return lasc::secure_add(sa, sb);
  }

  static std::vector<Matrix<FieldElement<P>>> secure_add(
      const std::vector<Matrix<FieldElement<P>>>& sa,
      const std::vector<Matrix<FieldElement<P>>>& sb) {
    return lasc::secure_add(sa, sb);
  }

  static FieldElement<P> private_inner_product(
      const std::vector<Vector<FieldElement<P>>>& va,
      const std::vector<Vector<FieldElement<P>>>& vb) {
    return lasc::private_inner_product(va, vb);
  }

  static Matrix<FieldElement<P>> private_matrix_product(
      const std::vector<Matrix<FieldElement<P>>>& A,
      const std::vector<Matrix<FieldElement<P>>>& B) {
    return lasc::private_matrix_product(A, B);
  }
};

// High-level Verifier component
template <std::uint64_t P>
class Verifier {
 public:
  static bool verify(
      const FieldElement<P>& secure_res,
      const FieldElement<P>& plain_res,
      bool throw_on_mismatch = false,
      const std::string& label = "") {
    return lasc::verify(secure_res, plain_res, throw_on_mismatch, label);
  }

  static bool verify(
      const Vector<FieldElement<P>>& secure_vec,
      const Vector<FieldElement<P>>& plain_vec,
      bool throw_on_mismatch = false,
      const std::string& label = "") {
    return lasc::verify(secure_vec, plain_vec, throw_on_mismatch, label);
  }

  static bool verify(
      const Matrix<FieldElement<P>>& secure_mat,
      const Matrix<FieldElement<P>>& plain_mat,
      bool throw_on_mismatch = false,
      const std::string& label = "") {
    return lasc::verify(secure_mat, plain_mat, throw_on_mismatch, label);
  }
};

}  // namespace lasc

#endif  // LASC_WORKLET3_UNIFIED_HPP_

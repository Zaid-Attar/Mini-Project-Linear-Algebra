#ifndef LASC_VERIFY_HPP_
#define LASC_VERIFY_HPP_

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "field_element.hpp"
#include "matrix.hpp"
#include "vector.hpp"

namespace lasc {

// Exception thrown when a secure computation result does not match the plaintext expectation
class VerificationMismatchError : public std::runtime_error {
 public:
  explicit VerificationMismatchError(const std::string& msg)
      : std::runtime_error(msg) {}
};

// ============================================================================
// Scalar Verification
// ============================================================================

// Asserts that a secure scalar computation matches an independently computed plaintext result.
template <std::uint64_t P>
bool verify(
    const FieldElement<P>& secure_res,
    const FieldElement<P>& plain_res,
    bool throw_on_mismatch = false,
    const std::string& label = "") {

  if (secure_res == plain_res) {
    return true;
  }

  std::ostringstream oss;
  oss << "Verification MISMATCH";
  if (!label.empty()) {
    oss << " [" << label << "]";
  }
  oss << ": Secure result (" << secure_res.value()
      << ") != Plaintext result (" << plain_res.value()
      << ") mod " << P;

  if (throw_on_mismatch) {
    throw VerificationMismatchError(oss.str());
  }

  std::cerr << oss.str() << '\n';
  return false;
}

// ============================================================================
// Vector Verification
// ============================================================================

// Compares a reconstructed vector against an independently computed plaintext vector.
template <std::uint64_t P>
bool verify(
    const Vector<FieldElement<P>>& secure_vec,
    const Vector<FieldElement<P>>& plain_vec,
    bool throw_on_mismatch = false,
    const std::string& label = "") {

  if (secure_vec.size() != plain_vec.size()) {
    std::string msg = "Verification dimension MISMATCH";
    if (!label.empty()) msg += " [" + label + "]";
    msg += ": secure size (" + std::to_string(secure_vec.size()) +
           ") != plain size (" + std::to_string(plain_vec.size()) + ")";
    if (throw_on_mismatch) {
      throw VectorDimensionError(msg);
    }
    std::cerr << msg << '\n';
    return false;
  }

  for (std::size_t i = 0; i < secure_vec.size(); ++i) {
    if (secure_vec[i] != plain_vec[i]) {
      std::ostringstream oss;
      oss << "Verification coordinate MISMATCH";
      if (!label.empty()) oss << " [" << label << "]";
      oss << " at index " << i << ": secure (" << secure_vec[i].value()
          << ") != plain (" << plain_vec[i].value() << ") mod " << P;

      if (throw_on_mismatch) {
        throw VerificationMismatchError(oss.str());
      }
      std::cerr << oss.str() << '\n';
      return false;
    }
  }

  return true;
}

// ============================================================================
// Matrix Verification
// ============================================================================

// Compares a reconstructed matrix against an independently computed plaintext matrix.
template <std::uint64_t P>
bool verify(
    const Matrix<FieldElement<P>>& secure_mat,
    const Matrix<FieldElement<P>>& plain_mat,
    bool throw_on_mismatch = false,
    const std::string& label = "") {

  if (secure_mat.rows() != plain_mat.rows() ||
      secure_mat.cols() != plain_mat.cols()) {
    std::string msg = "Verification matrix shape MISMATCH";
    if (!label.empty()) msg += " [" + label + "]";
    msg += ": secure shape (" + std::to_string(secure_mat.rows()) + "x" +
           std::to_string(secure_mat.cols()) + ") != plain shape (" +
           std::to_string(plain_mat.rows()) + "x" +
           std::to_string(plain_mat.cols()) + ")";
    if (throw_on_mismatch) {
      throw MatrixDimensionError(msg);
    }
    std::cerr << msg << '\n';
    return false;
  }

  for (std::size_t r = 0; r < secure_mat.rows(); ++r) {
    for (std::size_t c = 0; c < secure_mat.cols(); ++c) {
      if (secure_mat(r, c) != plain_mat(r, c)) {
        std::ostringstream oss;
        oss << "Verification cell MISMATCH";
        if (!label.empty()) oss << " [" << label << "]";
        oss << " at (" << r << ", " << c << "): secure ("
            << secure_mat(r, c).value() << ") != plain ("
            << plain_mat(r, c).value() << ") mod " << P;

        if (throw_on_mismatch) {
          throw VerificationMismatchError(oss.str());
        }
        std::cerr << oss.str() << '\n';
        return false;
      }
    }
  }

  return true;
}

}  // namespace lasc

#endif  // LASC_VERIFY_HPP_

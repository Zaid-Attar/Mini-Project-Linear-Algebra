#ifndef LASC_VERIFY_HPP_
#define LASC_VERIFY_HPP_

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "field_element.hpp"
#include "matrix.hpp"
#include "vector.hpp"

using namespace std;

namespace lasc {

class VerificationMismatchError : public runtime_error {
 public:
  explicit VerificationMismatchError(const string& msg)
      : runtime_error(msg) {}
};

template <uint64_t P>
bool verify(
    const FieldElement<P>& secure_res,
    const FieldElement<P>& plain_res,
    bool throw_on_mismatch = false,
    const string& label = "") {

  if (secure_res == plain_res) {
    return true;
  }

  ostringstream oss;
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

  cerr << oss.str() << '\n';
  return false;
}

template <uint64_t P>
bool verify(
    const Vector<FieldElement<P>>& secure_vec,
    const Vector<FieldElement<P>>& plain_vec,
    bool throw_on_mismatch = false,
    const string& label = "") {

  if (secure_vec.size() != plain_vec.size()) {
    string msg = "Verification dimension MISMATCH";
    if (!label.empty()) msg += " [" + label + "]";
    msg += ": secure size (" + to_string(secure_vec.size()) +
           ") != plain size (" + to_string(plain_vec.size()) + ")";
    if (throw_on_mismatch) {
      throw VectorDimensionError(msg);
    }
    cerr << msg << '\n';
    return false;
  }

  for (size_t i = 0; i < secure_vec.size(); ++i) {
    if (secure_vec[i] != plain_vec[i]) {
      ostringstream oss;
      oss << "Verification coordinate MISMATCH";
      if (!label.empty()) oss << " [" << label << "]";
      oss << " at index " << i << ": secure (" << secure_vec[i].value()
          << ") != plain (" << plain_vec[i].value() << ") mod " << P;

      if (throw_on_mismatch) {
        throw VerificationMismatchError(oss.str());
      }
      cerr << oss.str() << '\n';
      return false;
    }
  }

  return true;
}

template <uint64_t P>
bool verify(
    const Matrix<FieldElement<P>>& secure_mat,
    const Matrix<FieldElement<P>>& plain_mat,
    bool throw_on_mismatch = false,
    const string& label = "") {

  if (secure_mat.rows() != plain_mat.rows() ||
      secure_mat.cols() != plain_mat.cols()) {
    string msg = "Verification matrix shape MISMATCH";
    if (!label.empty()) msg += " [" + label + "]";
    msg += ": secure shape (" + to_string(secure_mat.rows()) + "x" +
           to_string(secure_mat.cols()) + ") != plain shape (" +
           to_string(plain_mat.rows()) + "x" +
           to_string(plain_mat.cols()) + ")";
    if (throw_on_mismatch) {
      throw MatrixDimensionError(msg);
    }
    cerr << msg << '\n';
    return false;
  }

  for (size_t r = 0; r < secure_mat.rows(); ++r) {
    for (size_t c = 0; c < secure_mat.cols(); ++c) {
      if (secure_mat(r, c) != plain_mat(r, c)) {
        ostringstream oss;
        oss << "Verification cell MISMATCH";
        if (!label.empty()) oss << " [" << label << "]";
        oss << " at (" << r << ", " << c << "): secure ("
            << secure_mat(r, c).value() << ") != plain ("
            << plain_mat(r, c).value() << ") mod " << P;

        if (throw_on_mismatch) {
          throw VerificationMismatchError(oss.str());
        }
        cerr << oss.str() << '\n';
        return false;
      }
    }
  }

  return true;
}

}

#endif


#ifndef LASC_VECTOR_HPP_
#define LASC_VECTOR_HPP_

#include <cstddef>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "matrix.hpp"

namespace lasc {

// Exception thrown when vector dimensions are incompatible.
class VectorDimensionError : public std::runtime_error {
 public:
  explicit VectorDimensionError(
      const std::string& msg = "Vector dimension mismatch")
      : std::runtime_error(msg) {}
};

template <typename T>
class Vector {
 public:
  using value_type = T;
  using size_type = std::size_t;

  // ---------- Constructors ----------

  // Default constructor: empty vector.
  Vector() = default;

  // Construct a vector of the given size using T().
  explicit Vector(size_type size) : data_(size, T()) {}

  // Construct a vector of the given size filled with a value.
  Vector(size_type size, const T& initial_value)
      : data_(size, initial_value) {}

  // Construct from an initializer list.
  Vector(std::initializer_list<T> list) : data_(list) {}

  // Construct from an existing std::vector.
  explicit Vector(const std::vector<T>& data) : data_(data) {}

  // Move construct from std::vector.
  explicit Vector(std::vector<T>&& data) noexcept
      : data_(std::move(data)) {}

  // ---------- Observers and Dimensions ----------

  size_type size() const noexcept {
    return data_.size();
  }

  bool empty() const noexcept {
    return data_.empty();
  }

  const std::vector<T>& data() const noexcept {
    return data_;
  }

  // Iterators.
  auto begin() noexcept { return data_.begin(); }
  auto end() noexcept { return data_.end(); }

  auto begin() const noexcept { return data_.begin(); }
  auto end() const noexcept { return data_.end(); }

  auto cbegin() const noexcept { return data_.cbegin(); }
  auto cend() const noexcept { return data_.cend(); }

  // ---------- Element Access ----------

  // Unchecked element access, like std::vector::operator[].
  const T& operator[](size_type index) const {
    return data_[index];
  }

  T& operator[](size_type index) {
    return data_[index];
  }

  // Bounds-checked element access.
  const T& at(size_type index) const {
    return data_.at(index);
  }

  T& at(size_type index) {
    return data_.at(index);
  }

  // ---------- Equality Operators ----------

  friend bool operator==(const Vector& lhs, const Vector& rhs) {
    return lhs.data_ == rhs.data_;
  }

  friend bool operator!=(const Vector& lhs, const Vector& rhs) {
    return !(lhs == rhs);
  }

  // ---------- Dimension Validation ----------

  void _check_compatible(
      const Vector& other,
      const std::string& op_name) const {
    if (size() != other.size()) {
      throw VectorDimensionError(
          "Dimension mismatch for " + op_name +
          ": lhs size " + std::to_string(size()) +
          " != rhs size " + std::to_string(other.size()));
    }
  }

  // ---------- Vector Addition: O(n) ----------

  Vector add(const Vector& other) const {
    _check_compatible(other, "vector addition");

    std::vector<T> result;
    result.reserve(size());

    for (size_type i = 0; i < size(); ++i) {
      result.push_back(data_[i] + other.data_[i]);
    }

    return Vector(std::move(result));
  }

  Vector operator+(const Vector& other) const {
    return add(other);
  }

  // ---------- Vector Subtraction: O(n) ----------

  Vector sub(const Vector& other) const {
    _check_compatible(other, "vector subtraction");

    std::vector<T> result;
    result.reserve(size());

    for (size_type i = 0; i < size(); ++i) {
      result.push_back(data_[i] - other.data_[i]);
    }

    return Vector(std::move(result));
  }

  Vector operator-(const Vector& other) const {
    return sub(other);
  }

  // ---------- Unary Negation: O(n) ----------

  Vector operator-() const {
    std::vector<T> result;
    result.reserve(size());

    for (size_type i = 0; i < size(); ++i) {
      result.push_back(-data_[i]);
    }

    return Vector(std::move(result));
  }

  // ---------- Scalar Multiplication: O(n) ----------

  Vector scale(const T& scalar) const {
    std::vector<T> result;
    result.reserve(size());

    for (size_type i = 0; i < size(); ++i) {
      result.push_back(data_[i] * scalar);
    }

    return Vector(std::move(result));
  }

  Vector operator*(const T& scalar) const {
    return scale(scalar);
  }

  friend Vector operator*(const T& scalar, const Vector& vec) {
    return vec.scale(scalar);
  }

  // ---------- Dot Product: O(n) ----------

  T dot(const Vector& other) const {
    _check_compatible(other, "dot product");

    T acc = T();

    for (size_type i = 0; i < size(); ++i) {
      acc = acc + (data_[i] * other.data_[i]);
    }

    return acc;
  }

  // ---------- Matrix Interoperability ----------

  // Convert to a 1 x N row matrix.
  Matrix<T> to_row_matrix() const {
    if (empty()) {
      throw VectorDimensionError(
          "Cannot convert empty vector to row matrix");
    }

    std::vector<std::vector<T>> grid;
    grid.emplace_back(data_);

    return Matrix<T>(grid);
  }

  // Convert to an N x 1 column matrix.
  Matrix<T> to_col_matrix() const {
    if (empty()) {
      throw VectorDimensionError(
          "Cannot convert empty vector to column matrix");
    }

    std::vector<std::vector<T>> grid;
    grid.reserve(size());

    for (const auto& value : data_) {
      grid.push_back(std::vector<T>{value});
    }

    return Matrix<T>(grid);
  }

  // ---------- Stream Output ----------

  friend std::ostream& operator<<(
      std::ostream& os,
      const Vector& vec) {
    os << "[";

    for (size_type i = 0; i < vec.size(); ++i) {
      os << (i == 0 ? " " : ", ") << vec.data_[i];
    }

    os << (vec.empty() ? "]" : " ]");

    return os;
  }

 private:
  std::vector<T> data_;
};

// ---------- Matrix * Vector Multiplication: O(rows * cols) ----------

template <typename T>
Vector<T> operator*(
    const Matrix<T>& mat,
    const Vector<T>& vec) {
  if (mat.cols() != vec.size()) {
    throw VectorDimensionError(
        "Matrix-Vector multiplication dimension mismatch: "
        "Matrix cols " + std::to_string(mat.cols()) +
        " != Vector size " + std::to_string(vec.size()));
  }

  std::vector<T> result;
  result.reserve(mat.rows());

  for (std::size_t i = 0; i < mat.rows(); ++i) {
    T acc = T();

    for (std::size_t j = 0; j < mat.cols(); ++j) {
      acc = acc + (mat(i, j) * vec[j]);
    }

    result.push_back(acc);
  }

  return Vector<T>(std::move(result));
}

}  // namespace lasc

#endif  // LASC_VECTOR_HPP_

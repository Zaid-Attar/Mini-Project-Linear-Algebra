#ifndef LASC_VECTOR_HPP_
#define LASC_VECTOR_HPP_

#include <vector>
#include <initializer_list>
#include <stdexcept>
#include <iostream>
#include <cstddef>
#include <utility>
#include "matrix.hpp"

namespace lasc {

// Exception thrown when vector dimensions are incompatible for operations
class VectorDimensionError : public std::runtime_error {
 public:
  explicit VectorDimensionError(const std::string& msg = "Vector dimension mismatch")
      : std::runtime_error(msg) {}
};

template <typename T>
class Vector {
 public:
  using value_type = T;
  using size_type = std::size_t; //an unsigned integer type for sizes.

  // ---------- Constructors ----------

  // Default constructor: Makes an Empty Vector
  Vector() : data_() {}

  // Explicit constructor: Make a Vector of given size initialized with default T() (zero)
  explicit Vector(size_type size) : data_(size, T()) {}

  // Explicit constructor: Make a Vector of given size filled with value
  Vector(size_type size, const T& initial_value) : data_(size, initial_value) {}

  // Explicit constructor: Make a Vector from initializer list: Vector<T> v = {a, b, c};
  Vector(std::initializer_list<T> list) : data_(list) {}

  // Explicit constructor: Make a Vector from existing std::vector
  explicit Vector(const std::vector<T>& data) : data_(data) {}
/////////////////////////////////////////////////////////////////////////////////////////
  // Explicit constructor: Move from existing std::vector
  explicit Vector(std::vector<T>&& data) noexcept : data_(std::move(data)) {}
/////////////////////////////////////////////////////////////////////////////////////////
  // ---------- Observers & Dimensions ----------

  // Returns the total number of elements in the vector (its length / dimension n)
  // 'const' guarantees this function will only read data, not modify it
  // 'noexcept' promises to the compiler that this function will never throw an exception
  size_type size() const noexcept {
    return data_.size();
  }

  // Returns true if the vector has 0 elements (is empty), false otherwise
  bool empty() const noexcept {
    return data_.empty();
  }

  // Returns a read-only (const) reference to the underlying std::vector
  // Useful when you need to inspect raw data or pass it to other code without making an expensive copy
  const std::vector<T>& data() const noexcept {
    return data_;
  }

  // Iterators for STL interoperability and range-for loops
  auto begin() noexcept { return data_.begin(); }
  auto end() noexcept { return data_.end(); }
  auto begin() const noexcept { return data_.begin(); }
  auto end() const noexcept { return data_.end(); }
  auto cbegin() const noexcept { return data_.cbegin(); }
  auto cend() const noexcept { return data_.cend(); }

  // ---------- Element Access ----------

  const T& operator[](size_type index) const {
    return data_[index];
  }

  T& operator[](size_type index) {
    return data_[index];
  }

  const T& at(size_type index) const {
    if (index >= data_.size()) {
      throw std::out_of_range("Vector index out of bounds");
    }
    return data_[index];
  }

  T& at(size_type index) {
    if (index >= data_.size()) {
      throw std::out_of_range("Vector index out of bounds");
    }
    return data_[index];
  }

  // ---------- Equality Operators ----------

  friend bool operator==(const Vector& lhs, const Vector& rhs) {
    if (lhs.size() != rhs.size()) {
      return false;
    }
    return lhs.data_ == rhs.data_;
  }

  friend bool operator!=(const Vector& lhs, const Vector& rhs) {
    return !(lhs == rhs);
  }

  // ---------- Validation Helper ----------

  void _check_compatible(const Vector& other, const std::string& op_name) const {
    if (data_.size() != other.size()) {
      throw VectorDimensionError(
          "Dimension mismatch for " + op_name + ": lhs size " +
          std::to_string(data_.size()) + " != rhs size " +
          std::to_string(other.size()));
    }
  }

  // ---------- Arithmetic Operations (Immutable / Value Semantics) ----------

  // Element-wise Vector Addition: O(n)
  Vector add(const Vector& other) const {
    _check_compatible(other, "vector addition");
    std::vector<T> result;
    result.reserve(data_.size());
    for (size_type i = 0; i < data_.size(); ++i) {
      result.push_back(data_[i] + other.data_[i]);
    }
    return Vector(std::move(result));
  }

  Vector operator+(const Vector& other) const {
    return add(other);
  }

  // Element-wise Vector Subtraction: O(n)
  Vector sub(const Vector& other) const {
    _check_compatible(other, "vector subtraction");
    std::vector<T> result;
    result.reserve(data_.size());
    for (size_type i = 0; i < data_.size(); ++i) {
      result.push_back(data_[i] - other.data_[i]);
    }
    return Vector(std::move(result));
  }

  Vector operator-(const Vector& other) const {
    return sub(other);
  }

  // Unary Negation: O(n)
  Vector operator-() const {
    std::vector<T> result;
    result.reserve(data_.size());
    for (size_type i = 0; i < data_.size(); ++i) {
      result.push_back(-data_[i]);
    }
    return Vector(std::move(result));
  }

  // Scalar Multiplication: O(n)
  Vector scale(const T& scalar) const {
    std::vector<T> result;
    result.reserve(data_.size());
    for (size_type i = 0; i < data_.size(); ++i) {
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

  // ---------- Inner Product (Dot Product): O(n) ----------
  // Computes sum of products over the finite field: sum(a_i * b_i)
  T dot(const Vector& other) const {
    _check_compatible(other, "dot product");
    T acc = T();
    for (size_type i = 0; i < data_.size(); ++i) {
      acc = acc + (data_[i] * other.data_[i]);
    }
    return acc;
  }

  // ---------- Matrix Interoperability ----------

  // Convert vector to a 1 x N row Matrix
  Matrix<T> to_row_matrix() const {
    if (empty()) {
      throw VectorDimensionError("Cannot convert empty vector to row matrix");
    }
    std::vector<std::vector<T>> grid(1, data_);
    return Matrix<T>(grid);
  }

  // Convert vector to an N x 1 column Matrix
  Matrix<T> to_col_matrix() const {
    if (empty()) {
      throw VectorDimensionError("Cannot convert empty vector to column matrix");
    }
    std::vector<std::vector<T>> grid(data_.size(), std::vector<T>(1));
    for (size_type i = 0; i < data_.size(); ++i) {
      grid[i][0] = data_[i];
    }
    return Matrix<T>(grid);
  }

  // ---------- Stream Output ----------

  friend std::ostream& operator<<(std::ostream& os, const Vector& vec) {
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
Vector<T> operator*(const Matrix<T>& mat, const Vector<T>& vec) {
  if (mat.cols() != vec.size()) {
    throw VectorDimensionError(
        "Matrix-Vector multiplication dimension mismatch: Matrix cols " +
        std::to_string(mat.cols()) + " != Vector size " +
        std::to_string(vec.size()));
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

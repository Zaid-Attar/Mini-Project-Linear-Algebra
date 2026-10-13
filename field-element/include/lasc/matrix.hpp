#ifndef LASC_MATRIX_HPP_
#define LASC_MATRIX_HPP_

#include <vector>
#include <stdexcept>
#include <iostream>
#include <iomanip>

namespace lasc {

// Exception thrown when matrix dimensions are incompatible for operations
class MatrixDimensionError : public std::runtime_error {
 public:
  explicit MatrixDimensionError(const std::string& msg = "Matrix dimension mismatch")
      : std::runtime_error(msg) {}
};

template <typename T>
class Matrix {
 public:
  using value_type = T;

  // ---------- Constructors ----------
  // Default constructor: 0x0 empty matrix
  Matrix() : rows_(0), cols_(0), data_() {}

  // Construct a rows x cols matrix, default-initialized (zeros)
  Matrix(size_t rows, size_t cols) 
      : rows_(rows), cols_(cols), data_(rows * cols, T::zero()) {
    if (rows == 0 || cols == 0) {
      throw MatrixDimensionError("Matrix dimensions must be greater than zero");
    }
  }

  // Construct from a 2D vector initializer list or existing vector of vectors
  Matrix(const std::vector<std::vector<T>>& grid) {
    if (grid.empty() || grid[0].empty()) {
      throw MatrixDimensionError("Cannot construct matrix from empty grid");
    }
    rows_ = grid.size();
    cols_ = grid[0].size();
    data_.reserve(rows_ * cols_);

    for (size_t i = 0; i < rows_; ++i) {
      if (grid[i].size() != cols_) {
        throw MatrixDimensionError("Inconsistent row lengths in matrix initialization");
      }
      for (size_t j = 0; j < cols_; ++j) {
        data_.push_back(grid[i][j]);
      }
    }
  }

  // ---------- Observers & Dimensions ----------
  size_t rows() const noexcept { return rows_; }
  size_t cols() const noexcept { return cols_; }
  bool is_square() const noexcept { return rows_ == cols_; }

  // ---------- Indexing (Row, Col) ----------
  T& operator()(size_t r, size_t c) {
    if (r >= rows_ || c >= cols_) {
      throw std::out_of_range("Matrix index out of bounds");
    }
    return data_[r * cols_ + c];
  }

  const T& operator()(size_t r, size_t c) const {
    if (r >= rows_ || c >= cols_) {
      throw std::out_of_range("Matrix index out of bounds");
    }
    return data_[r * cols_ + c];
  }

  // ---------- Equality Operator ----------
  friend bool operator==(const Matrix& lhs, const Matrix& rhs) {
    if (lhs.rows_ != rhs.rows_ || lhs.cols_ != rhs.cols_) {
      return false;
    }
    return lhs.data_ == rhs.data_;
  }

  friend bool operator!=(const Matrix& lhs, const Matrix& rhs) {
    return !(lhs == rhs);
  }

  // ---------- Basic Operations ----------
  // Element-wise Addition: O(n^2)
  Matrix operator+(const Matrix& other) const {
    if (rows_ != other.rows_ || cols_ != other.cols_) {
      throw MatrixDimensionError("Dimension mismatch for matrix addition");
    }
    Matrix result(rows_, cols_);
    for (size_t i = 0; i < data_.size(); ++i) {
      result.data_[i] = data_[i] + other.data_[i];
    }
    return result;
  }

  // Element-wise Subtraction: O(n^2)
  Matrix operator-(const Matrix& other) const {
    if (rows_ != other.rows_ || cols_ != other.cols_) {
      throw MatrixDimensionError("Dimension mismatch for matrix subtraction");
    }
    Matrix result(rows_, cols_);
    for (size_t i = 0; i < data_.size(); ++i) {
      result.data_[i] = data_[i] - other.data_[i];
    }
    return result;
  }

  // Scalar Multiplication: O(n^2)
  Matrix operator*(const T& scalar) const {
    Matrix result(rows_, cols_);
    for (size_t i = 0; i < data_.size(); ++i) {
      result.data_[i] = data_[i] * scalar;
    }
    return result;
  }

  // Friend operator for Scalar * Matrix
  friend Matrix operator*(const T& scalar, const Matrix& mat) {
    return mat * scalar;
  }

  // ---------- Matrix Transpose (A^T) : O(n^2) ----------
  Matrix transpose() const {
    Matrix result(cols_, rows_);
    for (size_t i = 0; i < rows_; ++i) {
      for (size_t j = 0; j < cols_; ++j) {
        result(j, i) = (*this)(i, j);
      }
    }
    return result;
  }

  // ---------- Matrix Multiplication : O(n^3) ----------
  Matrix operator*(const Matrix& other) const {
    if (cols_ != other.rows_) {
      throw MatrixDimensionError("Inner dimensions must match for matrix multiplication (Cols of A != Rows of B)");
    }

    Matrix result(rows_, other.cols_); // Initialized to zero

    // Standard O(n^3) triple nested loop over the field
    for (size_t i = 0; i < rows_; ++i) {
      for (size_t k = 0; k < cols_; ++k) {
        T temp = (*this)(i, k);
        for (size_t j = 0; j < other.cols_; ++j) {
          result(i, j) += temp * other(k, j);
        }
      }
    }
    return result;
  }

  // ---------- Stream Output ----------
  friend std::ostream& operator<<(std::ostream& os, const Matrix& mat) {
    for (size_t i = 0; i < mat.rows_; ++i) {
      os << "[ ";
      for (size_t j = 0; j < mat.cols_; ++j) {
        os << mat(i, j) << (j + 1 < mat.cols_ ? ", " : " ");
      }
      os << "]\n";
    }
    return os;
  }

 private:
  size_t rows_;
  size_t cols_;
  std::vector<T> data_; // Flattened 1D storage for cache locality
};

}  // namespace lasc

#endif  // LASC_MATRIX_HPP_
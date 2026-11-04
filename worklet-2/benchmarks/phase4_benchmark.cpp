#include <chrono>
#include <iostream>
#include <string>
#include <vector>

#include "lasc/determinant.hpp"
#include "lasc/inverse.hpp"
#include "lasc/rank.hpp"
#include "lasc/solve.hpp"

using Field = lasc::FieldElement<101>;

namespace {

lasc::Matrix<Field> make_matrix(std::size_t n) {
  std::vector<std::vector<Field>> values(n, std::vector<Field>(n, Field(0)));
  for (std::size_t row = 0; row < n; ++row) {
    for (std::size_t col = row; col < n; ++col) {
      values[row][col] = row == col ? Field(1) : Field((row + col) % 7);
    }
  }
  return lasc::Matrix<Field>(values);
}

template <typename Operation>
long long elapsed_us(Operation&& operation) {
  const auto start = std::chrono::steady_clock::now();
  operation();
  const auto stop = std::chrono::steady_clock::now();
  return std::chrono::duration_cast<std::chrono::microseconds>(stop - start)
      .count();
}

}  // namespace

int main() {
  std::cout << "size,rank_us,determinant_us,inverse_us,solve_us\n";
  for (const std::size_t size : {8U, 16U, 32U, 64U}) {
    const auto matrix = make_matrix(size);
    const lasc::Vector<Field> rhs(size, Field(1));
    volatile std::uint64_t sink = 0;
    const auto rank_time = elapsed_us(
        [&] { sink += lasc::rank(matrix); });
    const auto determinant_time = elapsed_us(
        [&] { sink += lasc::determinant(matrix).value(); });
    const auto inverse_time = elapsed_us(
        [&] { sink += lasc::matrix_inverse(matrix)(0, 0).value(); });
    const auto solve_time = elapsed_us(
        [&] { sink += lasc::solve(matrix, rhs)[0].value(); });
    std::cout << size << ',' << rank_time << ',' << determinant_time << ','
              << inverse_time << ',' << solve_time << '\n';
    std::cerr << "sink[" << size << "]=" << sink << '\n';
  }
}

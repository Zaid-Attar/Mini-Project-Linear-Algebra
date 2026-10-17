#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "determinant.hpp"
#include "gaussian.hpp"
#include "inverse.hpp"
#include "rank.hpp"
#include "solve.hpp"
#include "utility.hpp"

namespace {

template <typename T>
void print_matrix(const std::string& label, const lasc::Matrix<T>& m) {
  std::cout << label << "\n" << m;
}

}  // namespace

int main() {
  using Field = lasc::FieldElement<7>;

  std::cout << "========================================================\n";
  std::cout << "       Worklet 2: Gaussian Elimination & Linear Algebra      \n";
  std::cout << "========================================================\n\n";

  // Determinant demo: det([[3,1],[1,2]]) over GF(7)
  {
    std::cout << "1) Determinant example\n";
    lasc::Matrix<Field> a({{Field(3), Field(1)},
                           {Field(1), Field(2)}});
    print_matrix("   A = ", a);
    std::cout << "   det(A) = " << lasc::determinant(a) << " (mod 7)\n\n";
  }

  // Rank demo: matrix with dependent rows.
  {
    std::cout << "2) Rank example\n";
    lasc::Matrix<Field> r({{Field(1), Field(2), Field(3)},
                           {Field(2), Field(4), Field(6)},
                           {Field(1), Field(0), Field(1)}});
    print_matrix("   R = ", r);
    std::cout << "   rank(R) = " << lasc::rank(r) << "\n\n";
  }

  // Gaussian elimination demo: pivot detection and elimination.
  {
    std::cout << "3) Gaussian elimination / RREF example\n";
    lasc::Matrix<Field> g({{Field(2), Field(1), Field(3)},
                           {Field(1), Field(0), Field(2)},
                           {Field(0), Field(1), Field(1)}});
    auto reduced = lasc::rref(g);
    print_matrix("   Reduced matrix = ", reduced.first);
    std::cout << "   Pivot columns = [";
    for (std::size_t i = 0; i < reduced.second.size(); ++i) {
      if (i) std::cout << ", ";
      std::cout << reduced.second[i];
    }
    std::cout << "]\n\n";
  }

  // Inverse demo: 2x2 invertible matrix.
  {
    std::cout << "4) Matrix inverse example\n";
    lasc::Matrix<Field> inv_mat({{Field(1), Field(3)},
                                {Field(2), Field(5)}});
    print_matrix("   A = ", inv_mat);
    auto inv = lasc::matrix_inverse(inv_mat);
    print_matrix("   A^-1 = ", inv);
    std::cout << "   A * A^-1 = I (mod 7)\n\n";
  }

  // Solve demo: linear system Ax = b.
  {
    std::cout << "5) Solving a linear system\n";
    lasc::Matrix<Field> a({{Field(2), Field(1)},
                           {Field(1), Field(3)}});
    lasc::Vector<Field> b({Field(3), Field(5)});
    print_matrix("   A = ", a);
    std::cout << "   b = " << b << "\n";

    lasc::Vector<Field> x = lasc::solve(a, b);
    std::cout << "   x = " << x << "\n";

    lasc::Vector<Field> check(2);
    check[0] = (a(0, 0) * x[0]) + (a(0, 1) * x[1]);
    check[1] = (a(1, 0) * x[0]) + (a(1, 1) * x[1]);
    std::cout << "   A * x = " << check << "\n\n";
  }

  std::cout << "All worklet-2 algebra examples completed successfully.\n";
  return 0;
}

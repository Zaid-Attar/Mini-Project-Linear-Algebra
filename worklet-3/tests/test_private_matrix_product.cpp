#include <cassert>
#include <iostream>
#include <vector>

#include "field_element.hpp"
#include "matrix.hpp"
#include "private_matrix_product.hpp"
#include "secret_sharing.hpp"

int main() {
  using Field = lasc::FieldElement<97>;

  std::cout << "--- 1. Private Matrix Product: 2x2 Matrices mod 97 ---\n";
  {
    lasc::Matrix<Field> A(2, 2);
    A(0, 0) = Field(1); A(0, 1) = Field(2);
    A(1, 0) = Field(3); A(1, 1) = Field(4);

    lasc::Matrix<Field> B(2, 2);
    B(0, 0) = Field(5); B(0, 1) = Field(6);
    B(1, 0) = Field(7); B(1, 1) = Field(8);

    // Expected:
    // C(0, 0) = 1*5 + 2*7 = 19
    // C(0, 1) = 1*6 + 2*8 = 22
    // C(1, 0) = 3*5 + 4*7 = 43
    // C(1, 1) = 3*6 + 4*8 = 50
    auto A_shares = lasc::share(A, 3);
    auto B_shares = lasc::share(B, 3);

    lasc::Matrix<Field> C_reconstructed =
        lasc::private_matrix_product(A_shares, B_shares);

    assert(C_reconstructed.rows() == 2 && C_reconstructed.cols() == 2);
    assert(C_reconstructed(0, 0) == Field(19));
    assert(C_reconstructed(0, 1) == Field(22));
    assert(C_reconstructed(1, 0) == Field(43));
    assert(C_reconstructed(1, 1) == Field(50));

    std::cout << "Matrix product on shares succeeded:\n";
    std::cout << "  [" << C_reconstructed(0, 0) << ", " << C_reconstructed(0, 1) << "]\n";
    std::cout << "  [" << C_reconstructed(1, 0) << ", " << C_reconstructed(1, 1) << "]\n";
  }

  std::cout << "\n--- 2. Dimension Mismatch Error Handling ---\n";
  {
    lasc::Matrix<Field> A(2, 3);
    lasc::Matrix<Field> B(2, 2); // 2 != 3

    auto A_shares = lasc::share(A, 3);
    auto B_shares = lasc::share(B, 3);

    bool threw = false;
    try {
      (void)lasc::private_matrix_product(A_shares, B_shares);
    } catch (const lasc::MatrixDimensionError&) {
      threw = true;
    }
    assert(threw);
    std::cout << "Matrix dimension mismatch caught successfully!\n";
  }

  std::cout << "\nAll private matrix product tests passed!\n";
  return 0;
}

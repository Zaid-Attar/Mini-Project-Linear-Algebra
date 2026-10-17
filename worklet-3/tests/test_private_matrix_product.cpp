#include <cassert>
#include <iostream>
#include <vector>

#include "field_element.hpp"
#include "matrix.hpp"
#include "private_matrix_product.hpp"
#include "secret_sharing.hpp"

using namespace std;
using namespace lasc;

int main() {
  using Field = FieldElement<97>;

  cout << "--- 1. Private Matrix Product: 2x2 Matrices mod 97 ---\n";
  {
    Matrix<Field> A(2, 2);
    A(0, 0) = Field(1); A(0, 1) = Field(2);
    A(1, 0) = Field(3); A(1, 1) = Field(4);

    Matrix<Field> B(2, 2);
    B(0, 0) = Field(5); B(0, 1) = Field(6);
    B(1, 0) = Field(7); B(1, 1) = Field(8);

    auto A_shares = share(A, 3);
    auto B_shares = share(B, 3);

    Matrix<Field> C_reconstructed =
        private_matrix_product(A_shares, B_shares);

    assert(C_reconstructed.rows() == 2 && C_reconstructed.cols() == 2);
    assert(C_reconstructed(0, 0) == Field(19));
    assert(C_reconstructed(0, 1) == Field(22));
    assert(C_reconstructed(1, 0) == Field(43));
    assert(C_reconstructed(1, 1) == Field(50));

    cout << "Matrix product on shares succeeded:\n";
    cout << "  [" << C_reconstructed(0, 0) << ", " << C_reconstructed(0, 1) << "]\n";
    cout << "  [" << C_reconstructed(1, 0) << ", " << C_reconstructed(1, 1) << "]\n";
  }

  cout << "\n--- 2. Dimension Mismatch Error Handling ---\n";
  {
    Matrix<Field> A(2, 3);
    Matrix<Field> B(2, 2);

    auto A_shares = share(A, 3);
    auto B_shares = share(B, 3);

    bool threw = false;
    try {
      (void)private_matrix_product(A_shares, B_shares);
    } catch (const MatrixDimensionError&) {
      threw = true;
    }
    assert(threw);
    cout << "Matrix dimension mismatch caught successfully!\n";
  }

  cout << "\nAll private matrix product tests passed!\n";
  return 0;
}

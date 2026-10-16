#include <cassert>
#include <iostream>

#include "field_element.hpp"
#include "matrix.hpp"
#include "vector.hpp"
#include "verify.hpp"

int main() {
  using Field = lasc::FieldElement<97>;

  std::cout << "--- 1. Scalar Verification (TC-W3-09) ---\n";
  {
    Field sec(72);
    Field plain(72);
    Field wrong(71);

    assert(lasc::verify(sec, plain, true, "TC-W3-09 Match"));
    assert(!lasc::verify(sec, wrong, false, "TC-W3-09 Mismatch"));

    bool threw = false;
    try {
      lasc::verify(sec, wrong, true, "Strict Mismatch");
    } catch (const lasc::VerificationMismatchError&) {
      threw = true;
    }
    assert(threw);
    std::cout << "Scalar verification passed!\n";
  }

  std::cout << "\n--- 2. Vector Verification ---\n";
  {
    lasc::Vector<Field> v1(2);
    v1[0] = Field(7); v1[1] = Field(8);

    lasc::Vector<Field> v2(2);
    v2[0] = Field(7); v2[1] = Field(8);

    lasc::Vector<Field> v3(2);
    v3[0] = Field(7); v3[1] = Field(9);

    assert(lasc::verify(v1, v2, true, "Vector Match"));
    assert(!lasc::verify(v1, v3, false, "Vector Mismatch"));
    std::cout << "Vector verification passed!\n";
  }

  std::cout << "\n--- 3. Matrix Verification ---\n";
  {
    lasc::Matrix<Field> m1(2, 2);
    m1(0, 0) = Field(1); m1(0, 1) = Field(2);
    m1(1, 0) = Field(3); m1(1, 1) = Field(4);

    lasc::Matrix<Field> m2(2, 2);
    m2(0, 0) = Field(1); m2(0, 1) = Field(2);
    m2(1, 0) = Field(3); m2(1, 1) = Field(4);

    assert(lasc::verify(m1, m2, true, "Matrix Match"));
    std::cout << "Matrix verification passed!\n";
  }

  std::cout << "\nAll verification tests passed successfully!\n";
  return 0;
}

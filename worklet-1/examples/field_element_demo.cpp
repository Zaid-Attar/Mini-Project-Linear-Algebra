#include <iostream>
#include "../include/lasc/field_element.hpp"

int main() {
  std::cout << "========================================\n";
  std::cout << " FieldElement Demo (Finite Field F_7)  \n";
  std::cout << "========================================\n\n";

  using F7 = lasc::FieldElement<7>;

  F7 a(5);
  F7 b(4);
  F7 c(3);

  std::cout << "Field modulus: " << F7::modulus() << "\n";
  std::cout << "a = " << a << "\n";
  std::cout << "b = " << b << "\n";
  std::cout << "c = " << c << "\n\n";

  std::cout << "Addition:       5 + 4 mod 7 = " << (a + b) << "\n";
  std::cout << "Subtraction:    3 - 5 mod 7 = " << (c - a) << "\n";
  std::cout << "Multiplication: 3 * 5 mod 7 = " << (c * a) << "\n";
  std::cout << "Negation:      -3 mod 7     = " << (-c) << "\n\n";

  F7 inv_c = c.inverse();
  std::cout << "Multiplicative inverse of 3 mod 7 via Extended Euclid: " << inv_c << "\n";
  std::cout << "Verification: 3 * " << inv_c << " mod 7 = " << (c * inv_c) << "\n";

  std::cout << "Division: 3 / 5 mod 7 = " << (c / a) << "\n";
  std::cout << "Verification: (3 / 5) * 5 mod 7 = " << ((c / a) * a) << "\n\n";

  std::cout << "Handling zero inversion:\n";
  try {
    F7 zero(0);
    zero.inverse();
  } catch (const lasc::DivisionByZeroError& e) {
    std::cout << "  Successfully caught expected error: " << e.what() << "\n";
  }

  return 0;
}

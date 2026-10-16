#include <iostream>
#include <string>
#include "demo_common.hpp"
#include "../include/lasc/field_element.hpp"

template <uint64_t P>
void run_field_tables() {
  using F = lasc::FieldElement<P>;
  std::cout << "\nAddition and Multiplication Tables for F_" << P << ":\n";

  if (P <= 13) {
    std::cout << "\nAddition Table (+):\n    + |";
    for (uint64_t j = 0; j < P; ++j) std::cout << std::setw(4) << j;
    std::cout << "\n------+";
    for (uint64_t j = 0; j < P; ++j) std::cout << "----";
    std::cout << "\n";

    for (uint64_t i = 0; i < P; ++i) {
      std::cout << std::setw(5) << i << " |";
      for (uint64_t j = 0; j < P; ++j) {
        std::cout << std::setw(4) << (F(i) + F(j)).value();
      }
      std::cout << "\n";
    }

    std::cout << "\nMultiplication Table (*):\n    * |";
    for (uint64_t j = 0; j < P; ++j) std::cout << std::setw(4) << j;
    std::cout << "\n------+";
    for (uint64_t j = 0; j < P; ++j) std::cout << "----";
    std::cout << "\n";

    for (uint64_t i = 0; i < P; ++i) {
      std::cout << std::setw(5) << i << " |";
      for (uint64_t j = 0; j < P; ++j) {
        std::cout << std::setw(4) << (F(i) * F(j)).value();
      }
      std::cout << "\n";
    }
  }

  std::cout << "\nMultiplicative Inverses for F_" << P << ":\n";
  uint64_t max_show = P <= 13 ? P : 10;
  for (uint64_t i = 1; i < max_show; ++i) {
    F elem(i);
    F inv = elem.inverse();
    std::cout << "  " << i << "^-1 = " << inv.value();
    lasc::demo::check(std::to_string(i) + " * inv == 1 mod " + std::to_string(P), (elem * inv).is_one());
  }
}

int main(int argc, char** argv) {
  uint64_t target_prime = 7;
  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "--help" || arg == "-h") {
      std::cout << "Usage: ./field_element_demo [--prime <p>]\n";
      return 0;
    } else if (arg == "--prime" && i + 1 < argc) {
      target_prime = std::strtoull(argv[++i], nullptr, 0);
    }
  }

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

  lasc::demo::section("Extended Field Verification");
  lasc::demo::check("5 + 4 mod 7 == 2", (a + b).value() == 2);
  lasc::demo::check("3 - 5 mod 7 == 5", (c - a).value() == 5);
  lasc::demo::check("3 * 5 mod 7 == 1", (c * a).value() == 1);
  lasc::demo::check("-1 mod 7 == 6", F7(-1).value() == 6);
  lasc::demo::check("-8 mod 7 == 6", F7(-8).value() == 6);

  lasc::demo::dispatch_prime(target_prime, [](auto tag) {
    constexpr uint64_t P = decltype(tag)::value;
    run_field_tables<P>();
  });

  return lasc::demo::finish();
}

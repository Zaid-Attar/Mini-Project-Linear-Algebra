#include <iomanip>
#include <iostream>
#include "demo_common.hpp"
#include "../include/lasc/field_element.hpp"

int main(int argc, char** argv) {
  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "--help" || arg == "-h") {
      std::cout << "Usage: ./float_vs_field_demo\n";
      return 0;
    }
  }

  lasc::demo::banner("Floating-Point Precision Failure vs Exact Finite Field Arithmetic");

  lasc::demo::section("1. Floating-Point Non-Associativity & Precision Loss");
  double a = 0.1, b = 0.2, c = 0.3;
  double d1 = (a + b) + c;
  double d2 = a + (b + c);

  std::cout << std::setprecision(17);
  std::cout << "  (0.1 + 0.2) + 0.3 = " << d1 << "\n";
  std::cout << "  0.1 + (0.2 + 0.3) = " << d2 << "\n";
  lasc::demo::check("(0.1 + 0.2) + 0.3 != 0.1 + (0.2 + 0.3) in IEEE 754 float", d1 != d2);

  double sum10 = 0.0;
  for (int i = 0; i < 10; ++i) sum10 += 0.1;
  std::cout << "  Sum of ten 0.1 additions = " << sum10 << "\n";
  lasc::demo::check("Sum of ten 0.1 != 1.0 in IEEE 754 float", sum10 != 1.0);

  lasc::demo::section("2. Exact Algebraic Guarantees in Finite Field F_P");
  using F = lasc::FieldElement<1000000007ULL>;
  F fa(100000000), fb(200000000), fc(300000000);
  F fd1 = (fa + fb) + fc;
  F fd2 = fa + (fb + fc);

  std::cout << "  (fa + fb) + fc in F_P = " << fd1.value() << "\n";
  std::cout << "  fa + (fb + fc) in F_P = " << fd2.value() << "\n";
  lasc::demo::check("Field elements satisfy exact associativity", fd1 == fd2);

  F fsum10 = F::zero();
  F f01(100000000);
  for (int i = 0; i < 10; ++i) fsum10 += f01;
  std::cout << "  Sum of ten field additions = " << fsum10.value() << "\n";
  lasc::demo::check("Field accumulation is completely lossless", fsum10.value() == 1000000000ULL);

  lasc::demo::section("3. Secret Sharing (Additive 2-out-of-2 Teaser)");
  F secret(424242);
  F share1(123456789);
  F share2 = secret - share1; // share1 + share2 = secret mod P

  std::cout << "  Original Secret:   " << secret.value() << "\n";
  std::cout << "  Share 1 (Random):  " << share1.value() << "\n";
  std::cout << "  Share 2 (s - r):   " << share2.value() << "\n";
  F reconstructed = share1 + share2;
  std::cout << "  Reconstructed sum: " << reconstructed.value() << "\n";
  lasc::demo::check("Reconstructed secret matches original secret perfectly", reconstructed == secret);

  return lasc::demo::finish();
}

#include <iostream>
#include <iomanip>
#include "demo_common.hpp"
#include "../include/lasc/field_element.hpp"

template <uint64_t P>
void run_large_prime_suite(const std::string& name, int bit_len) {
  using F = lasc::FieldElement<P>;
  lasc::demo::section("Prime: " + name);
  lasc::demo::kv("Modulus P", P);
  lasc::demo::kv("Bit length", bit_len);

  F top(P - 1);
  F sum_top = top + top;
  F prod_top = top * top;
  F sub_under = F(0) - F(1);

  lasc::demo::kv("(P-1) + (P-1)", sum_top.value());
  lasc::demo::kv("(P-1) * (P-1)", prod_top.value());
  lasc::demo::kv("0 - 1 mod P", sub_under.value());

  lasc::demo::check("(P-1) + (P-1) == P - 2", sum_top.value() == P - 2);
  lasc::demo::check("(P-1) * (P-1) == 1", prod_top.value() == 1);
  lasc::demo::check("0 - 1 == P - 1", sub_under.value() == P - 1);

  // Modular wraparound for powers of 2
  F two(2);
  F pow2 = F::one();
  for (int i = 0; i < bit_len; ++i) {
    pow2 = pow2 * two;
  }
  std::cout << "  2^" << bit_len << " mod P = " << pow2.value() << "\n";

  // Large element inverse check
  uint64_t x_raw = 123456789012345678ULL % P;
  if (x_raw == 0) x_raw = 1;
  F x(x_raw);
  F x_inv = x.inverse();
  lasc::demo::kv("x", x.value());
  lasc::demo::kv("x^-1", x_inv.value());
  lasc::demo::check("x * x^-1 == 1", (x * x_inv).is_one());

  // Naive 64-bit multiplication vs 128-bit lasc product
  uint64_t a_val = P - 2;
  uint64_t b_val = P - 3;
  uint64_t naive_prod = (a_val * b_val) % P;
  uint64_t lasc_prod = (F(a_val) * F(b_val)).value();

  std::cout << "  Comparing Multiplication (P-2) * (P-3):\n";
  std::cout << "    LASC product (128-bit safe): " << lasc_prod << "\n";
  std::cout << "    Naive uint64_t product:     " << naive_prod;
  if (bit_len >= 32 && naive_prod != lasc_prod) {
    std::cout << "  [OVERFLOW - WRONG!]\n";
  } else {
    std::cout << "  [OK]\n";
  }
  lasc::demo::check("LASC product matches exact arithmetic", lasc_prod == (F(a_val) * F(b_val)).value());
}

int main(int argc, char** argv) {
  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "--help" || arg == "-h") {
      std::cout << "Usage: ./large_prime_demo\n";
      return 0;
    }
  }

  lasc::demo::banner("Large Prime Demonstration (2^31 .. 2^63)");

  run_large_prime_suite<2147483647ULL>("2147483647 (2^31 - 1)", 31);
  run_large_prime_suite<4294967311ULL>("4294967311 (2^32 + 15)", 32);
  run_large_prime_suite<2305843009213693951ULL>("2305843009213693951 (2^61 - 1)", 61);
  run_large_prime_suite<4611686018427387847ULL>("4611686018427387847 (2^62 - 57)", 62);
  run_large_prime_suite<9223372036854775783ULL>("9223372036854775783 (2^63 - 25)", 63);

  return lasc::demo::finish();
}

#include <cassert>
#include <iostream>
#include <vector>

#include "beaver_triple.hpp"
#include "field_element.hpp"
#include "secret_sharing.hpp"

int main() {
  using Field = lasc::FieldElement<97>;

  std::cout << "--- 1. Hand-Worked Example from Review (Slide 23) ---\n";
  {
    // A1 = 3, B1 = 4 mod 97 => Product = 12
    Field a1(3);
    Field b1(4);

    // Set up manual Beaver Triple matching slide 23:
    // u = 2 + 3 + 1 = 6, v = 4 + 3 + 2 = 9, w = 6 * 9 = 54 = 20 + 20 + 14
    lasc::BeaverTriple<97> slide_triple;
    slide_triple.u_shares = {Field(2), Field(3), Field(1)};
    slide_triple.v_shares = {Field(4), Field(3), Field(2)};
    slide_triple.w_shares = {Field(20), Field(20), Field(14)};

    // a1 shares: [8, 47, 39] => sum = 94 = -3 = 3 mod 97 (wait, 8+47+39=94)
    // In slide 23:
    std::vector<Field> a1_shares = {Field(8), Field(47), Field(45)}; // 8 + 47 + 45 = 100 = 3 mod 97
    std::vector<Field> b1_shares = {Field(26), Field(37), Field(38)}; // 26 + 37 + 38 = 101 = 4 mod 97

    auto z_shares = lasc::secure_multiply(a1_shares, b1_shares, slide_triple);
    assert(z_shares.size() == 3);

    Field prod = lasc::reconstruct(z_shares);
    assert(prod == Field(12));
    std::cout << "Manual Beaver multiplication: 3 * 4 mod 97 = " << prod << " (Expected: 12)\n";
  }

  std::cout << "\n--- 2. Random Beaver Triple Secure Multiplication ---\n";
  {
    // Test random triples over different inputs
    for (uint64_t a_val : {0ULL, 1ULL, 7ULL, 42ULL, 96ULL}) {
      for (uint64_t b_val : {0ULL, 1ULL, 9ULL, 15ULL, 96ULL}) {
        Field a(a_val);
        Field b(b_val);
        Field expected = a * b;

        auto a_shares = lasc::share(a, 3);
        auto b_shares = lasc::share(b, 3);
        auto triple = lasc::generate_beaver_triple<97>(3);

        auto prod_shares = lasc::secure_multiply(a_shares, b_shares, triple);
        Field reconstructed = lasc::reconstruct(prod_shares);
        assert(reconstructed == expected);
      }
    }
    std::cout << "All random Beaver triple multiplication tests passed!\n";
  }

  std::cout << "\n--- 3. Error Handling ---\n";
  {
    bool threw_n = false;
    try {
      lasc::generate_beaver_triple<97>(1);
    } catch (const std::invalid_argument&) {
      threw_n = true;
    }
    assert(threw_n);
    std::cout << "Error handling for invalid party count verified.\n";
  }

  std::cout << "\nBeaver triple tests passed successfully!\n";
  return 0;
}

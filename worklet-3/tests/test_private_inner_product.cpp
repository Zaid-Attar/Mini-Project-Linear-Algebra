#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

#include "field_element.hpp"
#include "private_inner_product.hpp"
#include "secret_sharing.hpp"
#include "vector.hpp"

int main() {
  std::cout << "--- 1. TC-W3-07: Hand-Worked Length-2 Vectors mod 97 ---\n";
  {
    using Field = lasc::FieldElement<97>;
    lasc::Vector<Field> va(2);
    va[0] = Field(3);
    va[1] = Field(7);

    lasc::Vector<Field> vb(2);
    vb[0] = Field(4);
    vb[1] = Field(2);

    // Plaintext expected: 3*4 + 7*2 = 12 + 14 = 26
    Field expected = (Field(3) * Field(4)) + (Field(7) * Field(2));
    assert(expected == Field(26));

    auto va_shares = lasc::share(va, 3);
    auto vb_shares = lasc::share(vb, 3);

    Field secure_result = lasc::private_inner_product(va_shares, vb_shares);
    std::cout << "Secure inner product result: " << secure_result
              << " | Expected: " << expected << '\n';
    assert(secure_result == expected);
  }

  std::cout << "\n--- 2. TC-W3-08: Wraparound Modulo Prime ---\n";
  {
    using Field = lasc::FieldElement<17>;
    lasc::Vector<Field> va(2);
    va[0] = Field(15);
    va[1] = Field(10);

    lasc::Vector<Field> vb(2);
    vb[0] = Field(10);
    vb[1] = Field(5);

    // 15*10 + 10*5 = 150 + 50 = 200 = 13 mod 17
    Field expected = (Field(15) * Field(10)) + (Field(10) * Field(5));
    assert(expected == Field(13));

    auto va_shares = lasc::share(va, 3);
    auto vb_shares = lasc::share(vb, 3);

    Field secure_result = lasc::private_inner_product(va_shares, vb_shares);
    std::cout << "Secure inner product with wraparound: " << secure_result
              << " | Expected: " << expected << '\n';
    assert(secure_result == expected);
  }

  std::cout << "\n--- 3. Company Similarity Score (Mane Sir PDF Scenario) ---\n";
  {
    // Company A: [3, 7, 2]
    // Company B: [4, 1, 5]
    // Inner product: 3*4 + 7*1 + 2*5 = 12 + 7 + 10 = 29
    using Field = lasc::FieldElement<97>;
    lasc::Vector<Field> comp_a(3);
    comp_a[0] = Field(3);
    comp_a[1] = Field(7);
    comp_a[2] = Field(2);

    lasc::Vector<Field> comp_b(3);
    comp_b[0] = Field(4);
    comp_b[1] = Field(1);
    comp_b[2] = Field(5);

    Field expected_score = (Field(3)*Field(4)) + (Field(7)*Field(1)) + (Field(2)*Field(5));
    assert(expected_score == Field(29));

    auto shares_a = lasc::share(comp_a, 3);
    auto shares_b = lasc::share(comp_b, 3);

    Field sim_score = lasc::private_inner_product(shares_a, shares_b);
    std::cout << "Company similarity inner product score: " << sim_score
              << " (Expected: 29)\n";
    assert(sim_score == expected_score);
  }

  std::cout << "\n--- 4. Boundary Cases: n=2 and Length=1 ---\n";
  {
    using Field = lasc::FieldElement<97>;
    lasc::Vector<Field> single_a(1);
    single_a[0] = Field(9);

    lasc::Vector<Field> single_b(1);
    single_b[0] = Field(8);

    // Minimum parties n = 2
    auto sa = lasc::share(single_a, 2);
    auto sb = lasc::share(single_b, 2);

    Field res = lasc::private_inner_product(sa, sb);
    assert(res == Field(72));
    std::cout << "Boundary n=2, length=1 passed: 9 * 8 = " << res << '\n';
  }

  std::cout << "\n--- 5. Error Handling: Dimension Mismatch (TC-W3-15) ---\n";
  {
    using Field = lasc::FieldElement<97>;
    lasc::Vector<Field> v2(2);
    lasc::Vector<Field> v3(3);

    auto s2 = lasc::share(v2, 3);
    auto s3 = lasc::share(v3, 3);

    bool threw = false;
    try {
      (void)lasc::private_inner_product(s2, s3);
    } catch (const lasc::VectorDimensionError&) {
      threw = true;
    }
    assert(threw);
    std::cout << "Dimension mismatch successfully caught!\n";
  }

  std::cout << "\nAll private inner product tests passed successfully!\n";
  return 0;
}

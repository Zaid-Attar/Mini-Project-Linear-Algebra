#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

#include "field_element.hpp"
#include "private_inner_product.hpp"
#include "secret_sharing.hpp"
#include "vector.hpp"

using namespace std;
using namespace lasc;

int main() {
  cout << "--- 1. TC-W3-07: Hand-Worked Length-2 Vectors mod 97 ---\n";
  {
    using Field = FieldElement<97>;
    Vector<Field> va(2);
    va[0] = Field(3);
    va[1] = Field(7);

    Vector<Field> vb(2);
    vb[0] = Field(4);
    vb[1] = Field(2);

    Field expected = (Field(3) * Field(4)) + (Field(7) * Field(2));
    assert(expected == Field(26));

    auto va_shares = share(va, 3);
    auto vb_shares = share(vb, 3);

    Field secure_result = private_inner_product(va_shares, vb_shares);
    cout << "Secure inner product result: " << secure_result
         << " | Expected: " << expected << '\n';
    assert(secure_result == expected);
  }

  cout << "\n--- 2. TC-W3-08: Wraparound Modulo Prime ---\n";
  {
    using Field = FieldElement<17>;
    Vector<Field> va(2);
    va[0] = Field(15);
    va[1] = Field(10);

    Vector<Field> vb(2);
    vb[0] = Field(10);
    vb[1] = Field(5);

    Field expected = (Field(15) * Field(10)) + (Field(10) * Field(5));
    assert(expected == Field(13));

    auto va_shares = share(va, 3);
    auto vb_shares = share(vb, 3);

    Field secure_result = private_inner_product(va_shares, vb_shares);
    cout << "Secure inner product with wraparound: " << secure_result
         << " | Expected: " << expected << '\n';
    assert(secure_result == expected);
  }

  cout << "\n--- 3. Company Similarity Score (Mane Sir PDF Scenario) ---\n";
  {
    using Field = FieldElement<97>;
    Vector<Field> comp_a(3);
    comp_a[0] = Field(3);
    comp_a[1] = Field(7);
    comp_a[2] = Field(2);

    Vector<Field> comp_b(3);
    comp_b[0] = Field(4);
    comp_b[1] = Field(1);
    comp_b[2] = Field(5);

    Field expected_score = (Field(3)*Field(4)) + (Field(7)*Field(1)) + (Field(2)*Field(5));
    assert(expected_score == Field(29));

    auto shares_a = share(comp_a, 3);
    auto shares_b = share(comp_b, 3);

    Field sim_score = private_inner_product(shares_a, shares_b);
    cout << "Company similarity inner product score: " << sim_score
         << " (Expected: 29)\n";
    assert(sim_score == expected_score);
  }

  cout << "\n--- 4. Boundary Cases: n=2 and Length=1 ---\n";
  {
    using Field = FieldElement<97>;
    Vector<Field> single_a(1);
    single_a[0] = Field(9);

    Vector<Field> single_b(1);
    single_b[0] = Field(8);

    auto sa = share(single_a, 2);
    auto sb = share(single_b, 2);

    Field res = private_inner_product(sa, sb);
    assert(res == Field(72));
    cout << "Boundary n=2, length=1 passed: 9 * 8 = " << res << '\n';
  }

  cout << "\n--- 5. Error Handling: Dimension Mismatch (TC-W3-15) ---\n";
  {
    using Field = FieldElement<97>;
    Vector<Field> v2(2);
    Vector<Field> v3(3);

    auto s2 = share(v2, 3);
    auto s3 = share(v3, 3);

    bool threw = false;
    try {
      (void)private_inner_product(s2, s3);
    } catch (const VectorDimensionError&) {
      threw = true;
    }
    assert(threw);
    cout << "Dimension mismatch successfully caught!\n";
  }

  cout << "\nAll private inner product tests passed successfully!\n";
  return 0;
}

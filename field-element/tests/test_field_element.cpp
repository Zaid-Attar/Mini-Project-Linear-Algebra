#include <cassert>
#include <iostream>
#include <lasc/field_element.hpp>

// Compile-time checks for primality helper
static_assert(!lasc::detail::is_prime(0), "0 is not prime");
static_assert(!lasc::detail::is_prime(1), "1 is not prime");
static_assert(lasc::detail::is_prime(2), "2 is prime");
static_assert(lasc::detail::is_prime(3), "3 is prime");
static_assert(!lasc::detail::is_prime(4), "4 is composite");
static_assert(lasc::detail::is_prime(7), "7 is prime");
static_assert(lasc::detail::is_prime(11), "11 is prime");
static_assert(!lasc::detail::is_prime(15), "15 is composite");

void test_section_6_checklist_p7() {
  using F7 = lasc::FieldElement<7>;

  // 1. (5 + 4) = 2
  F7 a(5), b(4);
  F7 sum = a + b;
  assert(sum.value() == 2);
  assert(sum.value() < 7);

  // 2. (3 - 5) = 5
  F7 c(3), d(5);
  F7 diff = c - d;
  assert(diff.value() == 5);
  assert(diff.value() < 7);

  // 3. (3 * 5) = 1
  F7 prod = c * d;
  assert(prod.value() == 1);
  assert(prod.value() < 7);

  // 4. (-1) normalized = 6
  F7 neg1(-1);
  assert(neg1.value() == 6);

  // Additional negative reductions
  assert(F7(-8).value() == 6);
  assert(F7(-7).value() == 0);
  assert(F7(-14).value() == 0);
  assert(F7(-15).value() == 6);

  // 5. 0 negated = 0
  F7 zero(0);
  assert((-zero).value() == 0);
  assert(zero.is_zero());

  // Non-zero negation: -3 = 4
  assert((-c).value() == 4);
  assert((c + (-c)).value() == 0);

  // 6. (3^-1) = 5, because (3 * 5) mod 7 = 1
  F7 inv3 = c.inverse();
  assert(inv3.value() == 5);
  assert((c * inv3).value() == 1);

  // 7. (3 / 5) = (3 * 5^-1 mod 7) = (3 * 3 mod 7) = 2? Wait!
  // Let's compute: 5^-1 mod 7: 5 * 3 = 15 = 1 (mod 7), so 5^-1 = 3.
  // Then 3 / 5 = 3 * 3 = 9 mod 7 = 2.
  // Verification: 2 * 5 = 10 = 3 (mod 7). Correct!
  F7 div_res = c / d;
  assert(div_res.value() == 2);
  assert((div_res * d) == c);

  // 8. (a + a^-1) is not assumed to be 1
  // e.g. for c = 3: 3 + 5 = 8 mod 7 = 1 in this specific case,
  // but for d = 5: 5 + 3 = 1.
  // For a = 2: 2^-1 = 4 (since 2*4=8=1). 2 + 4 = 6 != 1!
  F7 two(2);
  assert((two + two.inverse()).value() == 6);  // Confirms a + a^-1 != 1 in general!

  // 9. Inverse and division of zero must throw DivisionByZeroError
  bool caught_inv_zero = false;
  try {
    zero.inverse();
  } catch (const lasc::DivisionByZeroError& e) {
    caught_inv_zero = true;
  }
  assert(caught_inv_zero);

  bool caught_div_zero = false;
  try {
    F7 res = c / zero;
    (void)res;
  } catch (const lasc::DivisionByZeroError& e) {
    caught_div_zero = true;
  }
  assert(caught_div_zero);

  // 10. Invariant: Result after each operation is always in [0, P)
  for (std::uint64_t x = 0; x < 7; ++x) {
    for (std::uint64_t y = 0; y < 7; ++y) {
      F7 fx(x), fy(y);
      assert((fx + fy).value() < 7);
      assert((fx - fy).value() < 7);
      assert((fx * fy).value() < 7);
      if (!fy.is_zero()) {
        assert((fx / fy).value() < 7);
      }
    }
  }

  // 11. Equality & Inequality
  assert(F7(5) == F7(5));
  assert(F7(5) != F7(2));
  assert(F7(12) == F7(5));  // 12 mod 7 == 5

  // 12. Identities: a + 0 = a, a * 1 = a
  for (std::uint64_t x = 0; x < 7; ++x) {
    F7 fx(x);
    assert(fx + F7::zero() == fx);
    assert(fx * F7::one() == fx);
  }

  // Subtraction where left operand is smaller
  F7 smaller(2), larger(5);
  assert((smaller - larger).value() == 4);  // (2 - 5) mod 7 = -3 = 4

  // Multiplication that wraps modulo 7
  F7 four(4);
  assert((four * four).value() == 2);  // 16 mod 7 = 2
}

void test_field_axioms_and_p11() {
  using F11 = lasc::FieldElement<11>;

  // Exhaustive multiplicative inverse check: a * a^-1 == 1 for all a != 0
  for (std::int64_t a = 1; a < 11; ++a) {
    F11 fa(a);
    F11 inv = fa.inverse();
    assert((fa * inv).value() == 1);
    assert((inv * fa).value() == 1);
    assert(inv.value() < 11);
    assert(inv.value() > 0);
  }

  // Associativity and Commutativity in F11
  F11 x(3), y(7), z(9);
  assert((x + y) == (y + x));
  assert((x * y) == (y * x));
  assert(((x + y) + z) == (x + (y + z)));
  assert(((x * y) * z) == (x * (y * z)));
  assert((x * (y + z)) == ((x * y) + (x * z)));  // Distributivity

  // Compound assignments
  F11 acc(4);
  acc += F11(9);  // 13 mod 11 = 2
  assert(acc.value() == 2);
  acc -= F11(5);  // (2 - 5) mod 11 = 8
  assert(acc.value() == 8);
  acc *= F11(3);  // 24 mod 11 = 2
  assert(acc.value() == 2);
  acc /= F11(2);  // 2 / 2 = 1
  assert(acc.value() == 1);

  // Mixed integer operations
  F11 val(5);
  assert((val + 3).value() == 8);
  assert((3 + val).value() == 8);
  assert((val - 8).value() == 8);   // (5 - 8) mod 11 = 8
  assert((10 - val).value() == 5);  // (10 - 5) mod 11 = 5
  assert((val * 2).value() == 10);
  assert((2 * val).value() == 10);
  assert(val == 5);
  assert(5 == val);
  assert(val != 4);
}

int main() {
  std::cout << "Running FieldElement tests...\n";

  test_section_6_checklist_p7();
  std::cout << "  [PASS] Section 6 Checklist for F_7\n";

  test_field_axioms_and_p11();
  std::cout << "  [PASS] Field axioms and exhaustive inverse checks for F_11\n";

  std::cout << "All tests passed successfully!\n";
  return 0;
}

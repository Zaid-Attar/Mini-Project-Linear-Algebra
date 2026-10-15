#include "test_framework.hpp"
#include "../include/lasc/field_element.hpp"

// Compile-time checks for primality helper
static_assert(!lasc::detail::is_prime(0), "0 is not prime");
static_assert(!lasc::detail::is_prime(1), "1 is not prime");
static_assert(lasc::detail::is_prime(2), "2 is prime");
static_assert(lasc::detail::is_prime(3), "3 is prime");
static_assert(!lasc::detail::is_prime(4), "4 is composite");
static_assert(lasc::detail::is_prime(7), "7 is prime");
static_assert(lasc::detail::is_prime(11), "11 is prime");
static_assert(!lasc::detail::is_prime(15), "15 is composite");

// 1. Basic Arithmetic and Normalization under F_7
TEST_CASE(FieldArithmetic, Section6ChecklistP7) {
  using F7 = lasc::FieldElement<7>;

  // (5 + 4) = 2
  F7 a(5), b(4);
  F7 sum = a + b;
  ASSERT_EQUALS(sum.value(), 2);
  ASSERT_TRUE(sum.value() < 7);

  // (3 - 5) = 5
  F7 c(3), d(5);
  F7 diff = c - d;
  ASSERT_EQUALS(diff.value(), 5);
  ASSERT_TRUE(diff.value() < 7);

  // (3 * 5) = 1
  F7 prod = c * d;
  ASSERT_EQUALS(prod.value(), 1);
  ASSERT_TRUE(prod.value() < 7);

  // (-1) normalized = 6
  F7 neg1(-1);
  ASSERT_EQUALS(neg1.value(), 6);

  // Additional negative reductions
  ASSERT_EQUALS(F7(-8).value(), 6);
  ASSERT_EQUALS(F7(-7).value(), 0);
  ASSERT_EQUALS(F7(-14).value(), 0);
  ASSERT_EQUALS(F7(-15).value(), 6);

  // 0 negated = 0
  F7 zero(0);
  ASSERT_EQUALS((-zero).value(), 0);
  ASSERT_TRUE(zero.is_zero());

  // Non-zero negation: -3 = 4
  ASSERT_EQUALS((-c).value(), 4);
  ASSERT_EQUALS((c + (-c)).value(), 0);

  // (3^-1) = 5, because (3 * 5) mod 7 = 1
  F7 inv3 = c.inverse();
  ASSERT_EQUALS(inv3.value(), 5);
  ASSERT_EQUALS((c * inv3).value(), 1);

  // (3 / 5) = (3 * 5^-1 mod 7) = (3 * 3 mod 7) = 2
  F7 div_res = c / d;
  ASSERT_EQUALS(div_res.value(), 2);
  ASSERT_TRUE((div_res * d) == c);

  // (a + a^-1) check: for a = 2, 2^-1 = 4, so 2 + 4 = 6 != 1
  F7 two(2);
  ASSERT_EQUALS((two + two.inverse()).value(), 6);
}

// 2. Exception Handling for Division by Zero
TEST_CASE(FieldErrors, DivisionByZero) {
  using F7 = lasc::FieldElement<7>;
  F7 zero(0);
  F7 c(3);

  ASSERT_THROWS(zero.inverse(), lasc::DivisionByZeroError);
  ASSERT_THROWS((void)(c / zero), lasc::DivisionByZeroError);
}

// 3. Field Invariants and Bounds Check ([0, P))
TEST_CASE(FieldInvariants, RangeAndIdentitiesP7) {
  using F7 = lasc::FieldElement<7>;

  for (std::uint64_t x = 0; x < 7; ++x) {
    for (std::uint64_t y = 0; y < 7; ++y) {
      F7 fx(x), fy(y);
      ASSERT_TRUE((fx + fy).value() < 7);
      ASSERT_TRUE((fx - fy).value() < 7);
      ASSERT_TRUE((fx * fy).value() < 7);
      if (!fy.is_zero()) {
        ASSERT_TRUE((fx / fy).value() < 7);
      }
    }
  }

  // Identities: a + 0 = a, a * 1 = a
  for (std::uint64_t x = 0; x < 7; ++x) {
    F7 fx(x);
    ASSERT_TRUE(fx + F7::zero() == fx);
    ASSERT_TRUE(fx * F7::one() == fx);
  }

  // Subtraction where left operand is smaller
  F7 smaller(2), larger(5);
  ASSERT_EQUALS((smaller - larger).value(), 4); // (2 - 5) mod 7 = -3 = 4

  // Multiplication that wraps modulo 7
  F7 four(4);
  ASSERT_EQUALS((four * four).value(), 2); // 16 mod 7 = 2
}

// 4. Equality, Inequality, and Congruence
TEST_CASE(FieldCore, EqualityAndCongruence) {
  using F7 = lasc::FieldElement<7>;

  ASSERT_TRUE(F7(5) == F7(5));
  ASSERT_TRUE(F7(5) != F7(2));
  ASSERT_TRUE(F7(12) == F7(5)); // 12 mod 7 == 5
}

// 5. Exhaustive Field Axioms and Inverses for F_11
TEST_CASE(FieldAxioms, ExhaustiveInversesAndF11) {
  using F11 = lasc::FieldElement<11>;

  // Exhaustive multiplicative inverse check: a * a^-1 == 1 for all a != 0
  for (std::int64_t a = 1; a < 11; ++a) {
    F11 fa(a);
    F11 inv = fa.inverse();
    ASSERT_EQUALS((fa * inv).value(), 1);
    ASSERT_EQUALS((inv * fa).value(), 1);
    ASSERT_TRUE(inv.value() < 11);
    ASSERT_TRUE(inv.value() > 0);
  }

  // Associativity and Commutativity in F11
  F11 x(3), y(7), z(9);
  ASSERT_TRUE((x + y) == (y + x));
  ASSERT_TRUE((x * y) == (y * x));
  ASSERT_TRUE(((x + y) + z) == (x + (y + z)));
  ASSERT_TRUE(((x * y) * z) == (x * (y * z)));
  ASSERT_TRUE((x * (y + z)) == ((x * y) + (x * z))); // Distributivity
}

// 6. Compound Assignments and Mixed Primitive Operations
TEST_CASE(FieldArithmetic, CompoundAndMixedOperations) {
  using F11 = lasc::FieldElement<11>;

  // Compound assignments
  F11 acc(4);
  acc += F11(9); // 13 mod 11 = 2
  ASSERT_EQUALS(acc.value(), 2);
  acc -= F11(5); // (2 - 5) mod 11 = 8
  ASSERT_EQUALS(acc.value(), 8);
  acc *= F11(3); // 24 mod 11 = 2
  ASSERT_EQUALS(acc.value(), 2);
  acc /= F11(2); // 2 / 2 = 1
  ASSERT_EQUALS(acc.value(), 1);

  // Mixed integer operations
  F11 val(5);
  ASSERT_EQUALS((val + 3).value(), 8);
  ASSERT_EQUALS((3 + val).value(), 8);
  ASSERT_EQUALS((val - 8).value(), 8);  // (5 - 8) mod 11 = 8
  ASSERT_EQUALS((10 - val).value(), 5); // (10 - 5) mod 11 = 5
  ASSERT_EQUALS((val * 2).value(), 10);
  ASSERT_EQUALS((2 * val).value(), 10);
  ASSERT_TRUE(val == 5);
  ASSERT_TRUE(5 == val);
  ASSERT_TRUE(val != 4);
}

int main() {
    return lasc::test::TestRegistry::instance().run_all();
}

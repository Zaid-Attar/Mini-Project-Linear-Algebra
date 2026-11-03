#include "test_framework.hpp"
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

TEST_CASE(FieldArithmetic, BasicOperationsP7) {
  using F7 = lasc::FieldElement<7>;

  // (5 + 4) = 2
  F7 a(5), b(4);
  F7 sum = a + b;
  ASSERT_EQUALS(sum.value(), 2ULL);
  ASSERT_TRUE(sum.value() < 7);

  // (3 - 5) = 5
  F7 c(3), d(5);
  F7 diff = c - d;
  ASSERT_EQUALS(diff.value(), 5ULL);
  ASSERT_TRUE(diff.value() < 7);

  // (3 * 5) = 1
  F7 prod = c * d;
  ASSERT_EQUALS(prod.value(), 1ULL);
  ASSERT_TRUE(prod.value() < 7);

  // (-1) normalized = 6
  F7 neg1(-1);
  ASSERT_EQUALS(neg1.value(), 6ULL);

  // Additional negative reductions
  ASSERT_EQUALS(F7(-8).value(), 6ULL);
  ASSERT_EQUALS(F7(-7).value(), 0ULL);
  ASSERT_EQUALS(F7(-14).value(), 0ULL);
  ASSERT_EQUALS(F7(-15).value(), 6ULL);

  // 0 negated = 0
  F7 zero(0);
  ASSERT_EQUALS((-zero).value(), 0ULL);
  ASSERT_TRUE(zero.is_zero());

  // Non-zero negation: -3 = 4
  ASSERT_EQUALS((-c).value(), 4ULL);
  ASSERT_EQUALS((c + (-c)).value(), 0ULL);

  // (3^-1) = 5, because (3 * 5) mod 7 = 1
  F7 inv3 = c.inverse();
  ASSERT_EQUALS(inv3.value(), 5ULL);
  ASSERT_EQUALS((c * inv3).value(), 1ULL);

  // (3 / 5) = (3 * 5^-1 mod 7) = (3 * 3 mod 7) = 2
  F7 div_res = c / d;
  ASSERT_EQUALS(div_res.value(), 2ULL);
  ASSERT_TRUE((div_res * d) == c);
}

TEST_CASE(FieldErrors, DivisionByZero) {
  using F7 = lasc::FieldElement<7>;
  F7 zero(0);
  F7 c(3);

  ASSERT_THROWS(zero.inverse(), lasc::DivisionByZeroError);
  ASSERT_THROWS((void)(c / zero), lasc::DivisionByZeroError);
}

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
}

TEST_CASE(FieldAxioms, ExhaustiveInversesAndF11) {
  using F11 = lasc::FieldElement<11>;

  for (std::int64_t a = 1; a < 11; ++a) {
    F11 fa(a);
    F11 inv = fa.inverse();
    ASSERT_EQUALS((fa * inv).value(), 1ULL);
    ASSERT_EQUALS((inv * fa).value(), 1ULL);
  }

  // Associativity and Commutativity in F11
  F11 x(3), y(7), z(9);
  ASSERT_TRUE((x + y) == (y + x));
  ASSERT_TRUE((x * y) == (y * x));
  ASSERT_TRUE(((x + y) + z) == (x + (y + z)));
  ASSERT_TRUE(((x * y) * z) == (x * (y * z)));
  ASSERT_TRUE((x * (y + z)) == ((x * y) + (x * z)));
}

int main() {
  return lasc::test::TestRegistry::instance().run_all();
}

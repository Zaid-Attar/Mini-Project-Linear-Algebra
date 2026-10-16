#include "test_framework.hpp"
#include "test_support.hpp"
#include "../include/lasc/field_element.hpp"

#include <vector>
#include <algorithm>

template <uint64_t P>
void check_fl01() {
  using F = lasc::FieldElement<P>;
  F z = F::zero();
  F o = F::one();

  for (uint64_t a_val = 0; a_val < P; ++a_val) {
    F a = F::from_canonical(a_val);

    // Additive & multiplicative identity
    ASSERT_EQUALS((a + z).value(), a.value());
    ASSERT_EQUALS((a * o).value(), a.value());

    // Additive inverse
    ASSERT_EQUALS((a + (-a)).value(), 0);

    // Multiplicative inverse & no zero divisors
    if (a_val != 0) {
      ASSERT_EQUALS((a * a.inverse()).value(), 1);
    }

    for (uint64_t b_val = 0; b_val < P; ++b_val) {
      F b = F::from_canonical(b_val);

      // Commutativity
      ASSERT_EQUALS((a + b).value(), (b + a).value());
      ASSERT_EQUALS((a * b).value(), (b * a).value());

      // No zero divisors
      if ((a * b).is_zero()) {
        ASSERT_TRUE(a.is_zero() || b.is_zero());
      }

      for (uint64_t c_val = 0; c_val < P; ++c_val) {
        F c = F::from_canonical(c_val);

        // Associativity
        ASSERT_EQUALS(((a + b) + c).value(), (a + (b + c)).value());
        ASSERT_EQUALS(((a * b) * c).value(), (a * (b * c)).value());

        // Distributivity
        ASSERT_EQUALS((a * (b + c)).value(), (a * b + a * c).value());
        ASSERT_EQUALS(((b + c) * a).value(), (b * a + c * a).value());
      }
    }
  }
}

TEST_CASE(FL01_ExhaustiveTriples_SmallPrimes) {
  check_fl01<2>();
  check_fl01<3>();
  check_fl01<5>();
  check_fl01<7>();
  check_fl01<11>();
  check_fl01<13>();
  check_fl01<17>();
  check_fl01<19>();
  check_fl01<23>();
  check_fl01<29>();
  check_fl01<31>();
}

template <uint64_t P>
void check_fl02(lasc::test::Rng& rng) {
  using F = lasc::FieldElement<P>;
  for (uint64_t a_val = 0; a_val < P; ++a_val) {
    F a = F::from_canonical(a_val);
    for (uint64_t b_val = 0; b_val < P; ++b_val) {
      F b = F::from_canonical(b_val);
      ASSERT_EQUALS((a + b).value(), (b + a).value());
      ASSERT_EQUALS(((a + b) - b).value(), a.value());
      if (b_val != 0) {
        ASSERT_EQUALS(((a * b) / b).value(), a.value());
      }
    }
  }

  for (size_t i = 0; i < 20000; ++i) {
    F a(rng.below(P));
    F b(rng.below(P));
    F c(rng.below(P));
    ASSERT_EQUALS(((a + b) + c).value(), (a + (b + c)).value());
    ASSERT_EQUALS(((a * b) * c).value(), (a * (b * c)).value());
    ASSERT_EQUALS((a * (b + c)).value(), (a * b + a * c).value());
  }
}

TEST_CASE(FL02_PairsAndRandom_MediumSmall) {
  auto rng = lasc::test::make_test_rng();
  check_fl02<101>(rng);
  check_fl02<257>(rng);
}

template <uint64_t P>
void check_fl03(lasc::test::Rng& rng, size_t count) {
  using F = lasc::FieldElement<P>;
  for (size_t i = 0; i < count; ++i) {
    F a(rng.below(P));
    F b(rng.below(P));
    F c(rng.below(P));

    ASSERT_EQUALS((a + b).value(), (b + a).value());
    ASSERT_EQUALS((a * b).value(), (b * a).value());
    ASSERT_EQUALS(((a + b) + c).value(), (a + (b + c)).value());
    ASSERT_EQUALS(((a * b) * c).value(), (a * (b * c)).value());
    ASSERT_EQUALS((a * (b + c)).value(), (a * b + a * c).value());
    ASSERT_EQUALS(((b + c) * a).value(), (b * a + c * a).value());

    if (!a.is_zero()) {
      ASSERT_EQUALS((a * a.inverse()).value(), 1);
    }
    if ((a * b).is_zero()) {
      ASSERT_TRUE(a.is_zero() || b.is_zero());
    }
  }
}

TEST_CASE(FL03_RandomTriples_PrimesSandM) {
  auto rng = lasc::test::make_test_rng();
  size_t count = 5000 * lasc::test::env_scale();

  lasc::test::for_each_prime(lasc::test::PrimesS{}, [&](auto tag) {
    constexpr uint64_t P = decltype(tag)::value;
    check_fl03<P>(rng, count);
  });
  lasc::test::for_each_prime(lasc::test::PrimesM{}, [&](auto tag) {
    constexpr uint64_t P = decltype(tag)::value;
    check_fl03<P>(rng, count);
  });
}

template <uint64_t P>
void check_fl04(lasc::test::Rng& rng, size_t count) {
  using F = lasc::FieldElement<P>;
  for (size_t i = 0; i < count; ++i) {
    F a(rng.below(P));
    F b(rng.below(P));

    // (a + b)^2 == a^2 + 2ab + b^2
    F left_sq = (a + b) * (a + b);
    F right_sq = a * a + F(2) * a * b + b * b;
    ASSERT_EQUALS(left_sq.value(), right_sq.value());

    // (a - b)(a + b) == a^2 - b^2
    F left_diff = (a - b) * (a + b);
    F right_diff = a * a - b * b;
    ASSERT_EQUALS(left_diff.value(), right_diff.value());

    // -a == (P - 1) * a
    ASSERT_EQUALS((-a).value(), (F(P - 1) * a).value());

    // (ab)^-1 == a^-1 * b^-1
    if (!a.is_zero() && !b.is_zero()) {
      ASSERT_EQUALS((a * b).inverse().value(), (a.inverse() * b.inverse()).value());
    }
  }
}

TEST_CASE(FL04_DerivedIdentities) {
  auto rng = lasc::test::make_test_rng();
  size_t count = 500 * lasc::test::env_scale();

  lasc::test::for_each_prime(lasc::test::PrimesS{}, [&](auto tag) {
    constexpr uint64_t P = decltype(tag)::value;
    check_fl04<P>(rng, count);
  });
}

template <uint64_t P>
void check_fl05(lasc::test::Rng& rng, size_t count) {
  using F = lasc::FieldElement<P>;
  for (size_t i = 0; i < count; ++i) {
    F a(rng.below(P));
    F b(rng.below(P));
    // Frobenius endomorphism in characteristic P: (a + b)^P == a^P + b^P
    F lhs = lasc::test::pow_ref(a + b, P);
    F rhs = lasc::test::pow_ref(a, P) + lasc::test::pow_ref(b, P);
    ASSERT_EQUALS(lhs.value(), rhs.value());
  }
}

TEST_CASE(FL05_Frobenius_Endomorphism) {
  auto rng = lasc::test::make_test_rng();
  size_t count = 100 * lasc::test::env_scale();

  // Test across smaller primes in PrimesS for speed
  check_fl05<2>(rng, count);
  check_fl05<3>(rng, count);
  check_fl05<5>(rng, count);
  check_fl05<7>(rng, count);
  check_fl05<11>(rng, count);
  check_fl05<13>(rng, count);
  check_fl05<17>(rng, count);
  check_fl05<19>(rng, count);
}

template <uint64_t P>
void check_fl06() {
  using F = lasc::FieldElement<P>;
  F acc = F::zero();
  F one = F::one();
  for (uint64_t i = 1; i < P; ++i) {
    acc += one;
    ASSERT_FALSE(acc.is_zero());
  }
  acc += one;
  ASSERT_TRUE(acc.is_zero());
}

TEST_CASE(FL06_Characteristic_Order) {
  check_fl06<2>();
  check_fl06<3>();
  check_fl06<5>();
  check_fl06<7>();
  check_fl06<11>();
  check_fl06<13>();
  check_fl06<17>();
  check_fl06<19>();
  check_fl06<23>();
  check_fl06<29>();
  check_fl06<31>();
  check_fl06<101>();
  check_fl06<257>();
}

template <uint64_t P>
void check_fl07() {
  using F = lasc::FieldElement<P>;
  // For each a != 0, x -> a*x is a bijection
  for (uint64_t a_val = 1; a_val < P; ++a_val) {
    F a(a_val);
    std::vector<bool> seen(P, false);
    for (uint64_t x_val = 0; x_val < P; ++x_val) {
      uint64_t res = (a * F(x_val)).value();
      ASSERT_FALSE(seen[res]);
      seen[res] = true;
    }
  }

  // For each a, x -> x + a is a bijection
  for (uint64_t a_val = 0; a_val < P; ++a_val) {
    F a(a_val);
    std::vector<bool> seen(P, false);
    for (uint64_t x_val = 0; x_val < P; ++x_val) {
      uint64_t res = (F(x_val) + a).value();
      ASSERT_FALSE(seen[res]);
      seen[res] = true;
    }
  }
}

TEST_CASE(FL07_Bijection_Properties) {
  check_fl07<7>();
  check_fl07<11>();
  check_fl07<101>();
}

int main(int argc, char** argv) {
  return lasc::test::TestRegistry::instance().run_all(argc, argv);
}

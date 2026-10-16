// ==============================================================================
// Answers to V1..V8 pinned from headers:
// V1: main() mechanism: returns lasc::test::TestRegistry::instance().run_all(argc, argv)
// V2: Multiplication uses __extension__(static_cast<unsigned __int128>(lhs.value_) * rhs.value_) % P when __SIZEOF_INT128__ is defined
// V3: Matrix has operator*, operator-, scalar *, transpose(), and operator+
// V4: Primality check is static_assert(detail::is_prime(P)) in FieldElement template definition
// V5: is_prime, normalize, and extended_euclid_inverse are inside namespace lasc::detail
// V6: Pinned behaviors:
//     - Vector == Vector different size returns false
//     - Matrix == Matrix different shape returns false
//     - Matrix(0, 0) throws MatrixDimensionError
//     - Matrix({}) throws MatrixDimensionError
//     - Matrix()(r, c) out of bounds throws std::out_of_range
//     - from_canonical asserts v < P in debug builds
//     - extended_euclid_inverse(a, m) with gcd != 1 throws std::runtime_error
// V7: FieldElement does not have pow(); tests use test_support.hpp's pow_ref
// V8: Maximum supported prime is P <= 2^63 - 1 due to int64_t normalization / Euclid casting
// ==============================================================================

#include "test_framework.hpp"
#include "test_support.hpp"
#include "../include/lasc/field_element.hpp"

#include <cstdint>
#include <climits>
#include <sstream>
#include <vector>

// --- Existing Tests (Preserved Intact) ---

// Compile-time checks for primality helper
static_assert(!lasc::detail::is_prime(0), "0 is not prime");
static_assert(!lasc::detail::is_prime(1), "1 is not prime");
static_assert(lasc::detail::is_prime(2), "2 is prime");
static_assert(lasc::detail::is_prime(3), "3 is prime");
static_assert(!lasc::detail::is_prime(4), "4 is composite");
static_assert(lasc::detail::is_prime(7), "7 is prime");
static_assert(lasc::detail::is_prime(11), "11 is prime");
static_assert(!lasc::detail::is_prime(15), "15 is composite");

TEST_CASE(FieldArithmetic, Section6ChecklistP7) {
  using F7 = lasc::FieldElement<7>;

  F7 a(5), b(4);
  F7 sum = a + b;
  ASSERT_EQUALS(sum.value(), 2);
  ASSERT_TRUE(sum.value() < 7);

  F7 c(3), d(5);
  F7 diff = c - d;
  ASSERT_EQUALS(diff.value(), 5);
  ASSERT_TRUE(diff.value() < 7);

  F7 prod = c * d;
  ASSERT_EQUALS(prod.value(), 1);
  ASSERT_TRUE(prod.value() < 7);

  F7 neg1(-1);
  ASSERT_EQUALS(neg1.value(), 6);
  ASSERT_EQUALS(F7(-8).value(), 6);

  F7 inv3 = c.inverse();
  ASSERT_EQUALS(inv3.value(), 5);
  ASSERT_EQUALS((c * inv3).value(), 1);

  F7 quot = c / d;
  ASSERT_EQUALS(quot.value(), 2);
  ASSERT_EQUALS((quot * d).value(), c.value());
}

TEST_CASE(FieldAxioms, ExhaustiveInversesAndAxiomsP11) {
  using F11 = lasc::FieldElement<11>;

  for (std::uint64_t i = 1; i < 11; ++i) {
    F11 elem(i);
    F11 inv = elem.inverse();
    ASSERT_EQUALS((elem * inv).value(), 1);
    ASSERT_EQUALS((inv * elem).value(), 1);
    ASSERT_EQUALS(inv.inverse().value(), elem.value());
  }

  F11 zero(0);
  F11 one(1);
  for (std::uint64_t i = 0; i < 11; ++i) {
    F11 elem(i);
    ASSERT_EQUALS((elem + zero).value(), elem.value());
    ASSERT_EQUALS((elem * one).value(), elem.value());
    ASSERT_EQUALS((elem + (-elem)).value(), 0);
  }
}

TEST_CASE(FieldErrors, DivisionByZeroHandling) {
  using F7 = lasc::FieldElement<7>;
  F7 zero(0);
  F7 nonzero(5);

  ASSERT_THROWS(zero.inverse(), lasc::DivisionByZeroError);
  ASSERT_THROWS(nonzero / zero, lasc::DivisionByZeroError);
  ASSERT_THROWS(zero / zero, lasc::DivisionByZeroError);
}

TEST_CASE(FieldAxioms, CompoundAndMixedOperations) {
  using F11 = lasc::FieldElement<11>;

  F11 acc(10);
  acc += F11(3);
  ASSERT_EQUALS(acc.value(), 2);
  acc -= F11(5);
  ASSERT_EQUALS(acc.value(), 8);
  acc *= F11(3);
  ASSERT_EQUALS(acc.value(), 2);
  acc /= F11(2);
  ASSERT_EQUALS(acc.value(), 1);

  F11 val(5);
  ASSERT_EQUALS((val + 3).value(), 8);
  ASSERT_EQUALS((3 + val).value(), 8);
  ASSERT_EQUALS((val - 8).value(), 8);
  ASSERT_EQUALS((10 - val).value(), 5);
  ASSERT_EQUALS((val * 2).value(), 10);
  ASSERT_EQUALS((2 * val).value(), 10);
  ASSERT_TRUE(val == 5);
  ASSERT_TRUE(5 == val);
  ASSERT_TRUE(val != 4);
}

// --- Section 5.1 New Tests: FE01 .. FE17 ---

template <uint64_t P>
void check_fe01() {
  using F = lasc::FieldElement<P>;
  ASSERT_EQUALS(F(0).value(), 0);
  ASSERT_EQUALS(F(static_cast<int64_t>(P)).value(), 0);
  if (P < static_cast<uint64_t>(INT64_MAX)) {
    ASSERT_EQUALS(F(static_cast<int64_t>(P + 1)).value(), 1);
    ASSERT_EQUALS(F(static_cast<int64_t>(-static_cast<int64_t>(P + 1))).value(), P - 1);
  }
  ASSERT_EQUALS(F(-1).value(), P - 1);
  ASSERT_EQUALS(F(-static_cast<int64_t>(P)).value(), 0);

  ASSERT_EQUALS(F(static_cast<int64_t>(INT32_MIN)).value(), lasc::test::ref_reduce(INT32_MIN, P));
  ASSERT_EQUALS(F(static_cast<int64_t>(INT32_MAX)).value(), lasc::test::ref_reduce(INT32_MAX, P));
  ASSERT_EQUALS(F(INT64_MIN).value(), lasc::test::ref_reduce(INT64_MIN, P));
  ASSERT_EQUALS(F(INT64_MAX).value(), lasc::test::ref_reduce(INT64_MAX, P));
  ASSERT_EQUALS(F(INT64_MIN + 1).value(), lasc::test::ref_reduce(INT64_MIN + 1, P));
}

TEST_CASE(FE01_Normalization_AllPrimes) {
  lasc::test::for_each_prime(lasc::test::PrimesS{}, [](auto tag) {
    constexpr uint64_t P = decltype(tag)::value;
    check_fe01<P>();
  });
  lasc::test::for_each_prime(lasc::test::PrimesM{}, [](auto tag) {
    constexpr uint64_t P = decltype(tag)::value;
    check_fe01<P>();
  });

  // Known answers verified
  ASSERT_EQUALS(lasc::FieldElement<7>(INT64_MIN).value(), 6);
  ASSERT_EQUALS(lasc::FieldElement<7>(INT64_MAX).value(), 0);
  ASSERT_EQUALS(lasc::FieldElement<7>(INT32_MIN).value(), 5);

  ASSERT_EQUALS(lasc::FieldElement<2147483647>(INT64_MIN).value(), 2147483645);
  ASSERT_EQUALS(lasc::FieldElement<2147483647>(INT64_MAX).value(), 1);
  ASSERT_EQUALS(lasc::FieldElement<2147483647>(INT32_MIN).value(), 2147483646);
}

TEST_CASE(FE02_FromCanonical_RoundTrip) {
  lasc::test::for_each_prime(lasc::test::PrimesS{}, [](auto tag) {
    constexpr uint64_t P = decltype(tag)::value;
    using F = lasc::FieldElement<P>;
    auto z = F::from_canonical(0);
    ASSERT_EQUALS(z.value(), 0);
    auto top = F::from_canonical(P - 1);
    ASSERT_EQUALS(top.value(), P - 1);
  });
}

template <uint64_t P>
void check_fe03() {
  using F = lasc::FieldElement<P>;
  F z = F::zero();
  F o = F::one();
  ASSERT_TRUE(z.is_zero());
  ASSERT_FALSE(z.is_one());
  ASSERT_EQUALS(F::modulus(), P);
  if constexpr (P > 2) {
    ASSERT_FALSE(o.is_zero());
    ASSERT_TRUE(o.is_one());
  } else {
    ASSERT_TRUE(o.is_one());
    ASSERT_EQUALS((o + o).value(), 0);
  }

  F x(P > 2 ? 2 : 1);
  ASSERT_EQUALS((o * x).value(), x.value());
  ASSERT_EQUALS((z + x).value(), x.value());
  ASSERT_EQUALS((x * z).value(), 0);
}

TEST_CASE(FE03_Constants_Identities) {
  lasc::test::for_each_prime(lasc::test::PrimesS{}, [](auto tag) {
    constexpr uint64_t P = decltype(tag)::value;
    check_fe03<P>();
  });
  lasc::test::for_each_prime(lasc::test::PrimesM{}, [](auto tag) {
    constexpr uint64_t P = decltype(tag)::value;
    check_fe03<P>();
  });
}

template <uint64_t P>
void check_fe04(lasc::test::Rng& rng, size_t count) {
  using F = lasc::FieldElement<P>;
  F cur(rng.below(P));
  for (size_t i = 0; i < count; ++i) {
    uint64_t op = rng.below(6);
    uint64_t rand_val = rng.below(P);
    F other(rand_val);
    switch (op) {
      case 0: cur = cur + other; break;
      case 1: cur = cur - other; break;
      case 2: cur = cur * other; break;
      case 3:
        if (!other.is_zero()) cur = cur / other;
        break;
      case 4: cur = -cur; break;
      case 5: cur = cur + static_cast<int64_t>(rng.range_signed(-100, 100)); break;
    }
    ASSERT_TRUE(cur.value() < P);
  }
}

TEST_CASE(FE04_CanonicalInvariant_RandomOps) {
  auto rng = lasc::test::make_test_rng();
  size_t count = 10000 * lasc::test::env_scale();
  lasc::test::for_each_prime(lasc::test::PrimesS{}, [&](auto tag) {
    constexpr uint64_t P = decltype(tag)::value;
    check_fe04<P>(rng, count);
  });
  lasc::test::for_each_prime(lasc::test::PrimesM{}, [&](auto tag) {
    constexpr uint64_t P = decltype(tag)::value;
    check_fe04<P>(rng, count);
  });
}

template <uint64_t P>
void check_fe05() {
  using F = lasc::FieldElement<P>;
  F z(0);
  ASSERT_EQUALS((-z).value(), 0);
  ASSERT_TRUE(-z == 0);

  F top(P - 1);
  if constexpr (P > 2) {
    ASSERT_EQUALS((-top).value(), 1);
  } else {
    ASSERT_EQUALS((-top).value(), 1);
  }

  const uint64_t vals[] = {0ULL, 1ULL, P - 1, P / 2};
  for (uint64_t v : vals) {
    F x(v);
    ASSERT_EQUALS((x + (-x)).value(), 0);
    ASSERT_EQUALS((-(-x)).value(), x.value());
  }
}

TEST_CASE(FE05_Negation_Properties) {
  lasc::test::for_each_prime(lasc::test::PrimesS{}, [](auto tag) {
    constexpr uint64_t P = decltype(tag)::value;
    check_fe05<P>();
  });
  lasc::test::for_each_prime(lasc::test::PrimesM{}, [](auto tag) {
    constexpr uint64_t P = decltype(tag)::value;
    check_fe05<P>();
  });
}

template <uint64_t P>
void check_fe06() {
  using F = lasc::FieldElement<P>;
  ASSERT_EQUALS((F(0) - F(1)).value(), P - 1);
  ASSERT_EQUALS((F(1) - F(2)).value(), P - 1);
  ASSERT_EQUALS((F(0) - F(P - 1)).value(), 1);
  F x(P / 2);
  ASSERT_EQUALS((x - x).value(), 0);
}

TEST_CASE(FE06_SubUnderflow_Properties) {
  lasc::test::for_each_prime(lasc::test::PrimesS{}, [](auto tag) {
    constexpr uint64_t P = decltype(tag)::value;
    check_fe06<P>();
  });
  lasc::test::for_each_prime(lasc::test::PrimesM{}, [](auto tag) {
    constexpr uint64_t P = decltype(tag)::value;
    check_fe06<P>();
  });
}

template <uint64_t P>
void check_fe07() {
  using F = lasc::FieldElement<P>;
  if constexpr (P == 2) {
    ASSERT_EQUALS((F(1) + F(1)).value(), 0);
  } else {
    ASSERT_EQUALS((F(P - 1) + F(P - 1)).value(), P - 2);
  }
}

TEST_CASE(FE07_AddOverflow_Properties) {
  lasc::test::for_each_prime(lasc::test::PrimesS{}, [](auto tag) {
    constexpr uint64_t P = decltype(tag)::value;
    check_fe07<P>();
  });
  lasc::test::for_each_prime(lasc::test::PrimesM{}, [](auto tag) {
    constexpr uint64_t P = decltype(tag)::value;
    check_fe07<P>();
  });
}

template <uint64_t P>
void check_fe08(lasc::test::Rng& rng, size_t random_count) {
  using F = lasc::FieldElement<P>;
  ASSERT_EQUALS((F(P - 1) * F(P - 1)).value(), 1);
  if constexpr (P > 2) {
    ASSERT_EQUALS((F(P - 1) * F(2)).value(), P - 2);
  }

  auto edges = lasc::test::edge_values(P);
  for (auto e1 : edges) {
    for (auto e2 : edges) {
      ASSERT_EQUALS((F(e1) + F(e2)).value(), lasc::test::ref_addmod(e1, e2, P));
      ASSERT_EQUALS((F(e1) - F(e2)).value(), lasc::test::ref_submod(e1, e2, P));
      ASSERT_EQUALS((F(e1) * F(e2)).value(), lasc::test::ref_mulmod(e1, e2, P));
    }
  }

  for (size_t i = 0; i < random_count; ++i) {
    uint64_t a = rng.below(P);
    uint64_t b = rng.below(P);
    ASSERT_EQUALS((F(a) * F(b)).value(), lasc::test::ref_mulmod(a, b, P));
  }
}

TEST_CASE(FE08_MulExtremes_EdgeAndRandom) {
  auto rng = lasc::test::make_test_rng();
  size_t count = 5000 * lasc::test::env_scale();

  lasc::test::for_each_prime(lasc::test::PrimesS{}, [&](auto tag) {
    constexpr uint64_t P = decltype(tag)::value;
    check_fe08<P>(rng, count);
  });
  lasc::test::for_each_prime(lasc::test::PrimesM{}, [&](auto tag) {
    constexpr uint64_t P = decltype(tag)::value;
    check_fe08<P>(rng, count);
  });
}

TEST_CASE(FE09_Inverse_ExhaustiveSmallPrimes) {
  // P = 7 table: 1->1, 2->4, 3->5, 4->2, 5->3, 6->6
  std::vector<uint64_t> expected_p7 = {1, 4, 5, 2, 3, 6};
  for (size_t i = 0; i < expected_p7.size(); ++i) {
    ASSERT_EQUALS(lasc::FieldElement<7>(i + 1).inverse().value(), expected_p7[i]);
  }

  // P = 11 table: 1->1, 2->6, 3->4, 4->3, 5->9, 6->2, 7->8, 8->7, 9->5, 10->10
  std::vector<uint64_t> expected_p11 = {1, 6, 4, 3, 9, 2, 8, 7, 5, 10};
  for (size_t i = 0; i < expected_p11.size(); ++i) {
    ASSERT_EQUALS(lasc::FieldElement<11>(i + 1).inverse().value(), expected_p11[i]);
  }

  // P = 13 table: 1, 7, 9, 10, 8, 11, 2, 5, 3, 4, 6, 12
  std::vector<uint64_t> expected_p13 = {1, 7, 9, 10, 8, 11, 2, 5, 3, 4, 6, 12};
  for (size_t i = 0; i < expected_p13.size(); ++i) {
    ASSERT_EQUALS(lasc::FieldElement<13>(i + 1).inverse().value(), expected_p13[i]);
  }

  // Known answers:
  ASSERT_EQUALS(lasc::FieldElement<1000000007>(2).inverse().value(), 500000004);
  ASSERT_EQUALS(lasc::FieldElement<1000000007>(3).inverse().value(), 333333336);
  ASSERT_EQUALS(lasc::FieldElement<998244353>(2).inverse().value(), 499122177);

  auto rng = lasc::test::make_test_rng();
  size_t count = 1000 * lasc::test::env_scale();
  for (size_t i = 0; i < count; ++i) {
    uint64_t a = rng.below(2147483647 - 1) + 1;
    auto elem = lasc::FieldElement<2147483647>(a);
    ASSERT_EQUALS((elem * elem.inverse()).value(), 1);
  }
}

template <uint64_t P>
void check_fe10(lasc::test::Rng& rng, size_t count) {
  using F = lasc::FieldElement<P>;
  for (size_t i = 0; i < count; ++i) {
    uint64_t a = rng.below(P - 1) + 1;
    F elem(a);
    F fermat_inv = lasc::test::pow_ref(elem, P - 2);
    ASSERT_EQUALS(elem.inverse().value(), fermat_inv.value());
    ASSERT_EQUALS(lasc::test::pow_ref(elem, P - 1).value(), 1);
    ASSERT_EQUALS(lasc::test::pow_ref(elem, P).value(), elem.value());
  }
  ASSERT_EQUALS(lasc::test::pow_ref(F(0), P).value(), 0);
}

TEST_CASE(FE10_FermatCrossCheck_RandomElements) {
  auto rng = lasc::test::make_test_rng();
  size_t count = 200 * lasc::test::env_scale();
  lasc::test::for_each_prime(lasc::test::PrimesS{}, [&](auto tag) {
    constexpr uint64_t P = decltype(tag)::value;
    if constexpr (P > 2) {
      check_fe10<P>(rng, count);
    }
  });
}

template <uint64_t P>
void check_fe11(lasc::test::Rng& rng, size_t count) {
  using F = lasc::FieldElement<P>;
  for (size_t i = 0; i < count; ++i) {
    uint64_t a = rng.below(P);
    uint64_t b = rng.below(P - 1) + 1;
    F fa(a);
    F fb(b);
    F q = fa / fb;
    ASSERT_EQUALS((q * fb).value(), fa.value());
    ASSERT_EQUALS((fa / F(1)).value(), fa.value());
    ASSERT_EQUALS((F(0) / fb).value(), 0);
    ASSERT_EQUALS((fb / fb).value(), 1);
  }

  F zero(0);
  ASSERT_THROWS(F(5) / zero, lasc::DivisionByZeroError);
  ASSERT_THROWS(zero / zero, lasc::DivisionByZeroError);
  ASSERT_THROWS(zero.inverse(), lasc::DivisionByZeroError);
}

TEST_CASE(FE11_Division_OperationsAndErrors) {
  auto rng = lasc::test::make_test_rng();
  size_t count = 100 * lasc::test::env_scale();
  lasc::test::for_each_prime(lasc::test::PrimesS{}, [&](auto tag) {
    constexpr uint64_t P = decltype(tag)::value;
    check_fe11<P>(rng, count);
  });
}

TEST_CASE(FE12_CompoundAndMixed_Aliasing) {
  using F = lasc::FieldElement<11>;
  F a(4);
  a += a;
  ASSERT_EQUALS(a.value(), 8);
  a -= a;
  ASSERT_EQUALS(a.value(), 0);

  F b(3);
  b *= b;
  ASSERT_EQUALS(b.value(), 9);
  b /= b;
  ASSERT_EQUALS(b.value(), 1);

  F c(5);
  ASSERT_EQUALS((c + 5).value(), 10);
  ASSERT_EQUALS((5 - c).value(), 0);
  ASSERT_EQUALS((c * -1).value(), (-c).value());
}

template <uint64_t P>
void check_fe13() {
  using F = lasc::FieldElement<P>;
  for (int64_t k = -3; k <= 3; ++k) {
    ASSERT_TRUE(F(5) == F(5 + k * static_cast<int64_t>(P)));
  }
  if constexpr (P > 2) {
    ASSERT_TRUE(F(1) != F(2));
    ASSERT_FALSE(F(1) == F(2));
  }
}

TEST_CASE(FE13_Equality_EquivalenceRelations) {
  lasc::test::for_each_prime(lasc::test::PrimesS{}, [](auto tag) {
    constexpr uint64_t P = decltype(tag)::value;
    check_fe13<P>();
  });
}

TEST_CASE(FE14_Stream_CanonicalDecimal) {
  std::ostringstream oss1;
  oss1 << lasc::FieldElement<7>(5);
  ASSERT_EQUALS(oss1.str(), "5");

  std::ostringstream oss2;
  oss2 << lasc::FieldElement<2147483647>(-1);
  ASSERT_EQUALS(oss2.str(), "2147483646");
}

TEST_CASE(FE15_KnownAnswers_P2147483647) {
  using F = lasc::FieldElement<2147483647>;
  F x(123456789012345678LL);
  F y(987654321098765432LL);

  ASSERT_EQUALS((x * y).value(), 707563434ULL);
  ASSERT_EQUALS(x.inverse().value(), 2054233555ULL);
  ASSERT_EQUALS((x + y).value(), 251695900ULL);
  ASSERT_EQUALS((x - y).value(), 1144766638ULL);
  ASSERT_EQUALS((x / y).value(), 1158752828ULL);
}

TEST_CASE(FE16_IsPrime_Differential) {
  // Primes
  for (uint64_t p : {2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL, 65537ULL,
                     998244353ULL, 1000000007ULL, 2147483647ULL, 2147483659ULL,
                     4294967291ULL, 4294967311ULL}) {
    ASSERT_TRUE(lasc::detail::is_prime(p));
  }
  // Composites
  for (uint64_t c : {0ULL, 1ULL, 4ULL, 9ULL, 561ULL, 1105ULL, 1729ULL, 2047ULL,
                     3215031751ULL, 4294967297ULL}) {
    ASSERT_FALSE(lasc::detail::is_prime(c));
  }

  // Sieve of Eratosthenes up to 100,000
  constexpr uint64_t LIMIT = 100000;
  std::vector<bool> is_p(LIMIT + 1, true);
  is_p[0] = is_p[1] = false;
  for (uint64_t p = 2; p * p <= LIMIT; ++p) {
    if (is_p[p]) {
      for (uint64_t i = p * p; i <= LIMIT; i += p) {
        is_p[i] = false;
      }
    }
  }

  for (uint64_t n = 0; n <= LIMIT; ++n) {
    ASSERT_EQUALS(lasc::detail::is_prime(n), is_p[n]);
  }
}

TEST_CASE(FE17_FreeFunctions_NormalizeAndEuclid) {
  ASSERT_EQUALS(lasc::detail::normalize<7>(-1), 6);
  ASSERT_EQUALS(lasc::detail::normalize<7>(INT64_MIN), 6);
  ASSERT_EQUALS(lasc::detail::extended_euclid_inverse(3, 11), 4);
  ASSERT_EQUALS(lasc::detail::extended_euclid_inverse(2, 11), 6);
  ASSERT_THROWS(lasc::detail::extended_euclid_inverse(0, 11), lasc::DivisionByZeroError);
  // Non-coprime case pinned: throws std::runtime_error
  ASSERT_THROWS(lasc::detail::extended_euclid_inverse(4, 8), std::runtime_error);
}

int main(int argc, char** argv) {
  return lasc::test::TestRegistry::instance().run_all(argc, argv);
}

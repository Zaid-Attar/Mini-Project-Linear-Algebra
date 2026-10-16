#include "test_framework.hpp"
#include "test_support.hpp"
#include "../include/lasc/field_element.hpp"

#include <chrono>
#include <climits>
#include <cstdint>
#include <iomanip>
#include <iostream>

template <uint64_t P>
void check_fel01() {
  using F = lasc::FieldElement<P>;
  ASSERT_EQUALS(F(INT64_MIN).value(), lasc::test::ref_reduce(INT64_MIN, P));
  ASSERT_EQUALS(F(INT64_MAX).value(), lasc::test::ref_reduce(INT64_MAX, P));
  ASSERT_EQUALS(F(static_cast<int64_t>(INT32_MIN)).value(), lasc::test::ref_reduce(INT32_MIN, P));
}

TEST_CASE(FEL01_Normalization_ExtremeInts) {
  check_fel01<4294967311ULL>();
  check_fel01<2305843009213693951ULL>();
  check_fel01<4611686018427387847ULL>();
  check_fel01<9223372036854775783ULL>();

  // P = 2305843009213693951 (2^61 - 1)
  using M61 = lasc::FieldElement<2305843009213693951ULL>;
  ASSERT_EQUALS(M61(INT64_MIN).value(), 2305843009213693947ULL);
  ASSERT_EQUALS(M61(INT64_MAX).value(), 3ULL);
  ASSERT_EQUALS(M61(static_cast<int64_t>(INT32_MIN)).value(), 2305843007066210303ULL);

  // P = 9223372036854775783 (2^63 - 25)
  using M63 = lasc::FieldElement<9223372036854775783ULL>;
  ASSERT_EQUALS(M63(INT64_MIN).value(), 9223372036854775758ULL);
  ASSERT_EQUALS(M63(INT64_MAX).value(), 24ULL);
  ASSERT_EQUALS(M63(static_cast<int64_t>(INT32_MIN)).value(), 9223372034707292135ULL);
}

template <uint64_t P>
void check_fel02() {
  using F = lasc::FieldElement<P>;
  ASSERT_EQUALS((F(P - 1) * F(P - 1)).value(), 1);
  ASSERT_EQUALS((F(P - 1) + F(P - 1)).value(), P - 2);
  ASSERT_EQUALS((F(0) - F(1)).value(), P - 1);
  ASSERT_EQUALS((-F(0)).value(), 0);

  auto edges = lasc::test::edge_values(P);
  for (auto a : edges) {
    for (auto b : edges) {
      ASSERT_EQUALS((F(a) + F(b)).value(), lasc::test::ref_addmod(a, b, P));
      ASSERT_EQUALS((F(a) - F(b)).value(), lasc::test::ref_submod(a, b, P));
      ASSERT_EQUALS((F(a) * F(b)).value(), lasc::test::ref_mulmod(a, b, P));
      if (b != 0) {
        F q = F(a) / F(b);
        ASSERT_EQUALS((q * F(b)).value(), a);
      }
    }
  }
}

TEST_CASE(FEL02_Extremes_EdgeOperations) {
  lasc::test::for_each_prime(lasc::test::PrimesL{}, [](auto tag) {
    constexpr uint64_t P = decltype(tag)::value;
    check_fel02<P>();
  });
}

template <uint64_t P>
void check_fel03(lasc::test::Rng& rng, size_t count) {
  using F = lasc::FieldElement<P>;
  for (size_t i = 0; i < count; ++i) {
    uint64_t a = rng.below(P);
    uint64_t b = rng.below(P);
    uint64_t op = rng.below(3);
    if (op == 0) {
      ASSERT_EQUALS((F(a) + F(b)).value(), lasc::test::ref_addmod(a, b, P));
    } else if (op == 1) {
      ASSERT_EQUALS((F(a) - F(b)).value(), lasc::test::ref_submod(a, b, P));
    } else {
      ASSERT_EQUALS((F(a) * F(b)).value(), lasc::test::ref_mulmod(a, b, P));
    }
  }
}

TEST_CASE(FEL03_RandomDifferential_LargePrimes) {
  auto rng = lasc::test::make_test_rng();
  size_t count = 50000 * lasc::test::env_scale();
  lasc::test::for_each_prime(lasc::test::PrimesL{}, [&](auto tag) {
    constexpr uint64_t P = decltype(tag)::value;
    check_fel03<P>(rng, count);
  });
}

template <uint64_t P>
void check_fel04(lasc::test::Rng& rng, size_t count) {
  using F = lasc::FieldElement<P>;
  // inv(2) == (P + 1) / 2
  ASSERT_EQUALS(F(2).inverse().value(), (P + 1) / 2);

  for (size_t i = 0; i < count; ++i) {
    uint64_t a = rng.below(P - 1) + 1;
    F elem(a);
    F inv = elem.inverse();
    ASSERT_EQUALS((elem * inv).value(), 1);
    ASSERT_EQUALS((inv * elem).value(), 1);
  }
}

TEST_CASE(FEL04_Inverse_LargePrimes) {
  auto rng = lasc::test::make_test_rng();
  size_t count = 500 * lasc::test::env_scale();

  // Special known inverse for 2^61 - 1
  using M61 = lasc::FieldElement<2305843009213693951ULL>;
  ASSERT_EQUALS(M61(2).inverse().value(), 1152921504606846976ULL);

  lasc::test::for_each_prime(lasc::test::PrimesL{}, [&](auto tag) {
    constexpr uint64_t P = decltype(tag)::value;
    check_fel04<P>(rng, count);
  });
}

TEST_CASE(FEL05_KnownAnswers_LargePrimes) {
  uint64_t x_raw = 123456789012345678ULL;
  uint64_t y_raw = 987654321098765432ULL;

  // P = 2305843009213693951
  {
    using F = lasc::FieldElement<2305843009213693951ULL>;
    F x(x_raw);
    F y(y_raw);
    ASSERT_EQUALS((x * y).value(), 1974130249480659620ULL);
    ASSERT_EQUALS(x.inverse().value(), 1884067921235876792ULL);
    ASSERT_EQUALS((x + y).value(), 1111111110111111110ULL);
    ASSERT_EQUALS((x - y).value(), 1441645477127274197ULL);
    ASSERT_EQUALS((x / y).value(), 1669994350851358000ULL);
  }

  // P = 9223372036854775783
  {
    using F = lasc::FieldElement<9223372036854775783ULL>;
    F x(x_raw);
    F y(y_raw);
    ASSERT_EQUALS((x * y).value(), 2251749458989488269ULL);
    ASSERT_EQUALS(x.inverse().value(), 2012932989071905910ULL);
    ASSERT_EQUALS((x + y).value(), 1111111110111111110ULL);
    ASSERT_EQUALS((x - y).value(), 8359174504768356029ULL);
    ASSERT_EQUALS((x / y).value(), 5139100032285920631ULL);
  }
}

template <uint64_t P>
void check_fel06(lasc::test::Rng& rng, size_t count) {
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
  }
}

TEST_CASE(FEL06_FieldLaws_LargePrimes) {
  auto rng = lasc::test::make_test_rng();
  size_t count = 10000 * lasc::test::env_scale();
  lasc::test::for_each_prime(lasc::test::PrimesL{}, [&](auto tag) {
    constexpr uint64_t P = decltype(tag)::value;
    check_fel06<P>(rng, count);
  });
}

TEST_CASE(FEL07_AlgebraicStructure_PowerOfTwo) {
  // P = 2^61 - 1
  {
    using F = lasc::FieldElement<2305843009213693951ULL>;
    F two(2);
    F cur = F::one();
    for (int i = 0; i < 61; ++i) {
      cur = cur * two;
    }
    ASSERT_EQUALS(cur.value(), 1);
  }

  // P = 2^62 - 57
  {
    using F = lasc::FieldElement<4611686018427387847ULL>;
    F two(2);
    F cur = F::one();
    for (int i = 0; i < 62; ++i) {
      cur = cur * two;
    }
    ASSERT_EQUALS(cur.value(), 57);
  }

  // P = 2^63 - 25
  {
    using F = lasc::FieldElement<9223372036854775783ULL>;
    F two(2);
    F cur = F::one();
    for (int i = 0; i < 63; ++i) {
      cur = cur * two;
    }
    ASSERT_EQUALS(cur.value(), 25);
    cur = cur * two;
    ASSERT_EQUALS(cur.value(), 50);
  }
}

template <uint64_t P>
void bench_prime_ops(const char* name) {
  using F = lasc::FieldElement<P>;
  constexpr size_t N = 10000;
  F a(123456789ULL);
  F b(987654321ULL);

  auto t0 = std::chrono::high_resolution_clock::now();
  for (size_t i = 0; i < N; ++i) {
    a = a * b + F(1);
  }
  auto t1 = std::chrono::high_resolution_clock::now();
  double mul_ns = std::chrono::duration<double, std::nano>(t1 - t0).count() / N;

  t0 = std::chrono::high_resolution_clock::now();
  for (size_t i = 1; i <= 1000; ++i) {
    F inv = F(i).inverse();
    (void)inv;
  }
  t1 = std::chrono::high_resolution_clock::now();
  double inv_ns = std::chrono::duration<double, std::nano>(t1 - t0).count() / 1000;

  std::cout << "  [" << name << "] Mul: " << std::fixed << std::setprecision(1) << mul_ns
            << " ns/op | Inv: " << inv_ns << " ns/op\n";
}

TEST_CASE(FEL08_TimingReport_MulAndInverse) {
  std::cout << "\nTiming benchmark report for Tier L primes (no assertions):\n";
  bench_prime_ops<4294967311ULL>("P = 2^32 + 15");
  bench_prime_ops<2305843009213693951ULL>("P = 2^61 - 1");
  bench_prime_ops<4611686018427387847ULL>("P = 2^62 - 57");
  bench_prime_ops<9223372036854775783ULL>("P = 2^63 - 25");
}

int main(int argc, char** argv) {
  return lasc::test::TestRegistry::instance().run_all(argc, argv);
}

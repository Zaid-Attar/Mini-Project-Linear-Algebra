#include "test_framework.hpp"
#include "test_support.hpp"
#include "../include/lasc/field_element.hpp"
#include "../include/lasc/vector.hpp"

#include <vector>

std::vector<size_t> get_vector_sizes() {
  if (lasc::test::env_flag("LASC_TEST_STRESS")) {
    return {1, 2, 3, 7, 16, 100, 1000, 10000, 100000, 1000000};
  }
  return {1, 2, 3, 7, 16, 100, 1000, 10000};
}

template <uint64_t P>
void check_vcl01_04(lasc::test::Rng& rng) {
  using F = lasc::FieldElement<P>;
  auto sizes = get_vector_sizes();

  for (size_t n : sizes) {
    auto a = lasc::test::random_vector<P>(n, rng);
    auto b = lasc::test::random_vector<P>(n, rng);

    // VCL02: AddSubRoundTrip
    ASSERT_TRUE((a + b) - b == a);
    ASSERT_TRUE((a - b) + b == a);

    // VCL03: ScaleInverse
    uint64_t s_raw = rng.below(P - 1) + 1;
    F s(s_raw);
    F s_inv = s.inverse();
    ASSERT_TRUE(s_inv * (s * a) == a);

    // VCL04: DotVsOracle
    std::vector<uint64_t> raw_a(n), raw_b(n);
    for (size_t i = 0; i < n; ++i) {
      raw_a[i] = a[i].value();
      raw_b[i] = b[i].value();
    }
    uint64_t expected_dot = lasc::test::ref_dot(raw_a, raw_b, P);
    ASSERT_EQUALS(a.dot(b).value(), expected_dot);
  }
}

TEST_CASE(VCL01_04_Ladder_AddSub_Scale_DotVsOracle) {
  auto rng = lasc::test::make_test_rng();
  check_vcl01_04<1000000007ULL>(rng);
  check_vcl01_04<2147483647ULL>(rng);
  check_vcl01_04<2305843009213693951ULL>(rng);
  check_vcl01_04<9223372036854775783ULL>(rng);
}

TEST_CASE(VCL05_DotKnownAnswers) {
  // n = 1000, P = 1000000007 -> 333833500
  {
    using F = lasc::FieldElement<1000000007ULL>;
    std::vector<F> vec;
    vec.reserve(1000);
    for (size_t i = 1; i <= 1000; ++i) {
      vec.push_back(F(i));
    }
    lasc::Vector<F> v(std::move(vec));
    ASSERT_EQUALS(v.dot(v).value(), 333833500ULL);
  }

  // n = 10000, P = 2305843009213693951 -> 333383335000
  {
    using F = lasc::FieldElement<2305843009213693951ULL>;
    std::vector<F> vec;
    vec.reserve(10000);
    for (size_t i = 1; i <= 10000; ++i) {
      vec.push_back(F(i));
    }
    lasc::Vector<F> v(std::move(vec));
    ASSERT_EQUALS(v.dot(v).value(), 333383335000ULL);
  }

  // n = 10000, P = 7 -> 2
  {
    using F = lasc::FieldElement<7>;
    std::vector<F> vec;
    vec.reserve(10000);
    for (size_t i = 1; i <= 10000; ++i) {
      vec.push_back(F(i));
    }
    lasc::Vector<F> v(std::move(vec));
    ASSERT_EQUALS(v.dot(v).value(), 2);
  }
}

TEST_CASE(VCL06_AllMax_DotProductSelf) {
  // n = 100, P = 7 -> 100 mod 7 = 2
  {
    using F = lasc::FieldElement<7>;
    lasc::Vector<F> v(100, F(6));
    ASSERT_EQUALS(v.dot(v).value(), 2);
  }

  // n = 100, P = 2^61 - 1 -> 100
  {
    using F = lasc::FieldElement<2305843009213693951ULL>;
    F top(2305843009213693950ULL);
    lasc::Vector<F> v(100, top);
    ASSERT_EQUALS(v.dot(v).value(), 100);
  }
}

TEST_CASE(VCL07_BilinearityLarge_10000Elements) {
  using F = lasc::FieldElement<1000000007ULL>;
  auto rng = lasc::test::make_test_rng();
  constexpr size_t N = 10000;
  auto a = lasc::test::random_vector<1000000007ULL>(N, rng);
  auto b = lasc::test::random_vector<1000000007ULL>(N, rng);
  auto c = lasc::test::random_vector<1000000007ULL>(N, rng);

  // Commutativity
  ASSERT_EQUALS(a.dot(b).value(), b.dot(a).value());

  // Bilinearity: a . (b + c) == a . b + a . c
  ASSERT_EQUALS(a.dot(b + c).value(), (a.dot(b) + a.dot(c)).value());

  // Scaling: (s * a) . b == s * (a . b)
  F s(314159265ULL);
  ASSERT_EQUALS((s * a).dot(b).value(), (s * a.dot(b)).value());
}

int main(int argc, char** argv) {
  return lasc::test::TestRegistry::instance().run_all(argc, argv);
}

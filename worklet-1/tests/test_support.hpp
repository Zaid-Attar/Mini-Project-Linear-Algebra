#ifndef LASC_TEST_SUPPORT_HPP_
#define LASC_TEST_SUPPORT_HPP_

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "test_framework.hpp"
#include "../include/lasc/field_element.hpp"
#include "../include/lasc/matrix.hpp"
#include "../include/lasc/vector.hpp"

namespace lasc::test {

// 4.1 Deterministic RNG: splitmix64
struct Rng {
  uint64_t s;

  explicit Rng(uint64_t seed = 0x9E3779B97F4A7C15ULL) : s(seed) {}

  uint64_t next() noexcept {
    uint64_t z = (s += 0x9E3779B97F4A7C15ULL);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    return z ^ (z >> 31);
  }

  // Unbiased rejection sampling for integers in [0, n)
  uint64_t below(uint64_t n) noexcept {
    if (n <= 1) return 0;
    uint64_t threshold = (0ULL - n) % n;  // (2^64 - n) % n
    while (true) {
      uint64_t r = next();
      if (r >= threshold) {
        return r % n;
      }
    }
  }

  // Generates integer in range [min_val, max_val] inclusive
  int64_t range_signed(int64_t min_val, int64_t max_val) noexcept {
    if (min_val >= max_val) return min_val;
    uint64_t span = static_cast<uint64_t>(max_val - min_val + 1);
    return min_val + static_cast<int64_t>(below(span));
  }
};

inline Rng make_test_rng() {
  return Rng(TestRegistry::instance().current_seed());
}

// 4.2 Compile-time prime lists & for_each_prime
template <std::uint64_t... Ps>
struct PrimeList {};

using PrimesS = PrimeList<2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 101, 257, 65537,
                          998244353ULL, 1000000007ULL, 2147483647ULL>;

using PrimesM = PrimeList<2147483659ULL, 4294967291ULL>;

using PrimesL = PrimeList<4294967311ULL, 2305843009213693951ULL,
                          4611686018427387847ULL, 9223372036854775783ULL>;

template <class F, std::uint64_t... Ps>
void for_each_prime(PrimeList<Ps...>, F&& f) {
  (f(std::integral_constant<std::uint64_t, Ps>{}), ...);
}

// 4.3 Test-local pow_ref (square-and-multiply)
template <std::uint64_t P>
FieldElement<P> pow_ref(FieldElement<P> base, uint64_t exp) {
  FieldElement<P> res = FieldElement<P>::one();
  FieldElement<P> b = base;
  while (exp > 0) {
    if (exp & 1) {
      res = res * b;
    }
    b = b * b;
    exp >>= 1;
  }
  return res;
}

// 4.4 Independent Oracles (pure raw integers, never call lasc)
inline uint64_t ref_addmod(uint64_t a, uint64_t b, uint64_t p) noexcept {
  return (a >= p - b) ? a - (p - b) : a + b;
}

inline uint64_t ref_submod(uint64_t a, uint64_t b, uint64_t p) noexcept {
  return (a >= b) ? a - b : a + (p - b);
}

#if defined(__SIZEOF_INT128__)
__extension__ typedef unsigned __int128 uint128_t;
__extension__ typedef __int128 int128_t;
#endif

inline uint64_t ref_mulmod(uint64_t a, uint64_t b, uint64_t p) noexcept {
#if defined(__SIZEOF_INT128__)
  return static_cast<uint64_t>((static_cast<uint128_t>(a) * b) % p);
#else
  uint64_t res = 0;
  uint64_t cur = a % p;
  while (b > 0) {
    if (b & 1) res = ref_addmod(res, cur, p);
    cur = ref_addmod(cur, cur, p);
    b >>= 1;
  }
  return res;
#endif
}

inline uint64_t ref_powmod(uint64_t a, uint64_t e, uint64_t p) noexcept {
  uint64_t res = 1 % p;
  uint64_t b = a % p;
  while (e > 0) {
    if (e & 1) {
      res = ref_mulmod(res, b, p);
    }
    b = ref_mulmod(b, b, p);
    e >>= 1;
  }
  return res;
}

inline uint64_t ref_invmod(uint64_t a, uint64_t p) noexcept {
  return ref_powmod(a, p - 2, p);
}

inline uint64_t ref_reduce(int64_t x, uint64_t p) noexcept {
#if defined(__SIZEOF_INT128__)
  int128_t p128 = static_cast<int128_t>(p);
  int128_t rem = (static_cast<int128_t>(x) % p128 + p128) % p128;
  return static_cast<uint64_t>(rem);
#else
  int64_t p_signed = static_cast<int64_t>(p);
  int64_t rem = x % p_signed;
  if (rem < 0) rem += p_signed;
  return static_cast<uint64_t>(rem);
#endif
}

inline std::vector<std::vector<uint64_t>> ref_matmul(
    const std::vector<std::vector<uint64_t>>& A,
    const std::vector<std::vector<uint64_t>>& B,
    uint64_t p) {
  size_t r = A.size();
  size_t k_dim = A.empty() ? 0 : A[0].size();
  size_t c = B.empty() ? 0 : B[0].size();
  std::vector<std::vector<uint64_t>> C(r, std::vector<uint64_t>(c, 0));
  for (size_t i = 0; i < r; ++i) {
    for (size_t k = 0; k < k_dim; ++k) {
      uint64_t aik = A[i][k];
      for (size_t j = 0; j < c; ++j) {
        C[i][j] = ref_addmod(C[i][j], ref_mulmod(aik, B[k][j], p), p);
      }
    }
  }
  return C;
}

inline uint64_t ref_dot(const std::vector<uint64_t>& u, const std::vector<uint64_t>& v, uint64_t p) {
  uint64_t acc = 0;
  for (size_t i = 0; i < u.size(); ++i) {
    acc = ref_addmod(acc, ref_mulmod(u[i], v[i], p), p);
  }
  return acc;
}

// 4.5 Generators and Converters
template <uint64_t P>
Vector<FieldElement<P>> random_vector(size_t n, Rng& rng) {
  std::vector<FieldElement<P>> vec;
  vec.reserve(n);
  for (size_t i = 0; i < n; ++i) {
    vec.push_back(FieldElement<P>::from_canonical(rng.below(P)));
  }
  return Vector<FieldElement<P>>(std::move(vec));
}

template <uint64_t P>
Matrix<FieldElement<P>> random_matrix(size_t r, size_t c, Rng& rng) {
  std::vector<std::vector<FieldElement<P>>> grid(r, std::vector<FieldElement<P>>(c));
  for (size_t i = 0; i < r; ++i) {
    for (size_t j = 0; j < c; ++j) {
      grid[i][j] = FieldElement<P>::from_canonical(rng.below(P));
    }
  }
  return Matrix<FieldElement<P>>(grid);
}

inline std::vector<std::vector<uint64_t>> random_raw_matrix(size_t r, size_t c, uint64_t p, Rng& rng) {
  std::vector<std::vector<uint64_t>> grid(r, std::vector<uint64_t>(c, 0));
  for (size_t i = 0; i < r; ++i) {
    for (size_t j = 0; j < c; ++j) {
      grid[i][j] = rng.below(p);
    }
  }
  return grid;
}

template <uint64_t P>
Matrix<FieldElement<P>> to_lasc(const std::vector<std::vector<uint64_t>>& raw) {
  size_t r = raw.size();
  size_t c = raw.empty() ? 0 : raw[0].size();
  std::vector<std::vector<FieldElement<P>>> grid(r, std::vector<FieldElement<P>>(c));
  for (size_t i = 0; i < r; ++i) {
    for (size_t j = 0; j < c; ++j) {
      grid[i][j] = FieldElement<P>::from_canonical(raw[i][j]);
    }
  }
  return Matrix<FieldElement<P>>(grid);
}

template <uint64_t P>
std::vector<std::vector<uint64_t>> from_lasc(const Matrix<FieldElement<P>>& mat) {
  std::vector<std::vector<uint64_t>> grid(mat.rows(), std::vector<uint64_t>(mat.cols()));
  for (size_t i = 0; i < mat.rows(); ++i) {
    for (size_t j = 0; j < mat.cols(); ++j) {
      grid[i][j] = mat(i, j).value();
    }
  }
  return grid;
}

// 4.6 Edge values for testing
inline std::vector<uint64_t> edge_values(uint64_t P) {
  std::vector<uint64_t> raw = {
      0, 1, 2, 3,
      P - 1, P > 2 ? P - 2 : 0, P > 3 ? P - 3 : 0,
      (P - 1) / 2, (P + 1) / 2,
      (1ULL << 31) % P,
      ((1ULL << 32) - 1) % P,
      (1ULL << 32) % P,
      ((1ULL << 32) + 1) % P,
      (1ULL << 62) % P,
      0x7FFFFFFFFFFFFFFFULL % P  // 2^63 - 1
  };
  std::vector<uint64_t> result;
  for (auto v : raw) {
    if (v < P) {
      result.push_back(v);
    }
  }
  std::sort(result.begin(), result.end());
  result.erase(std::unique(result.begin(), result.end()), result.end());
  return result;
}

// 4.7 Environment helpers
inline bool env_flag(const char* name) {
  const char* val = std::getenv(name);
  if (!val) return false;
  return std::string(val) == "1" || std::string(val) == "true" || std::string(val) == "ON";
}

inline int env_scale() {
  const char* val = std::getenv("LASC_TEST_SCALE");
  if (!val) return 1;
  int s = std::atoi(val);
  return s > 0 ? s : 1;
}

}  // namespace lasc::test

#endif  // LASC_TEST_SUPPORT_HPP_

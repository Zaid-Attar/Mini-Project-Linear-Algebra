#ifndef LASC_FIELD_ELEMENT_HPP_
#define LASC_FIELD_ELEMENT_HPP_

#include <cassert>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <string>
#include <type_traits>

namespace lasc {

// Exception thrown when division by zero or inverse of zero is attempted
class DivisionByZeroError : public std::runtime_error {
 public:
  explicit DivisionByZeroError(const std::string& msg = "Division by zero in finite field")
      : std::runtime_error(msg) {}
};

namespace detail {

#if defined(__SIZEOF_INT128__)
__extension__ typedef unsigned __int128 uint128_t;
#endif

// Helper for constexpr modular multiplication
constexpr std::uint64_t constexpr_mulmod(std::uint64_t a, std::uint64_t b, std::uint64_t m) noexcept {
#if defined(__SIZEOF_INT128__)
  return static_cast<std::uint64_t>((static_cast<uint128_t>(a) * b) % m);
#else
  std::uint64_t res = 0;
  a %= m;
  while (b > 0) {
    if (b & 1) res = (res >= m - a) ? res - (m - a) : res + a;
    a = (a >= m - a) ? a - (m - a) : a + a;
    b >>= 1;
  }
  return res;
#endif
}

// Helper for constexpr modular exponentiation
constexpr std::uint64_t constexpr_powmod(std::uint64_t base, std::uint64_t exp, std::uint64_t mod) noexcept {
  std::uint64_t res = 1;
  base %= mod;
  while (exp > 0) {
    if (exp & 1) res = constexpr_mulmod(res, base, mod);
    base = constexpr_mulmod(base, base, mod);
    exp >>= 1;
  }
  return res;
}

// Compile-time primality test: trial division for small n, deterministic Miller-Rabin for large 64-bit n.
constexpr bool is_prime(std::uint64_t n) noexcept {
  if (n < 2) return false;
  if (n == 2 || n == 3 || n == 5 || n == 7 || n == 11 || n == 13 || n == 17 || n == 19 || n == 23 || n == 29 || n == 31 || n == 37) return true;
  if (n % 2 == 0 || n % 3 == 0 || n % 5 == 0 || n % 7 == 0 || n % 11 == 0 || n % 13 == 0 || n % 17 == 0 || n % 19 == 0 || n % 23 == 0 || n % 29 == 0 || n % 31 == 0 || n % 37 == 0) return false;
  if (n < 1000000) {
    for (std::uint64_t i = 41; i * i <= n; i += 6) {
      if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
  }

  // Deterministic Miller-Rabin for 64-bit integers using proven 7-base set
  std::uint64_t d = n - 1;
  int s = 0;
  while ((d & 1) == 0) {
    d >>= 1;
    ++s;
  }

  constexpr std::uint64_t bases[7] = {2ULL, 325ULL, 9375ULL, 28178ULL, 450775ULL, 9780504ULL, 1795265022ULL};
  for (std::uint64_t a : bases) {
    if (a % n == 0) continue;
    std::uint64_t x = constexpr_powmod(a, d, n);
    if (x == 1 || x == n - 1) continue;
    bool composite = true;
    for (int r = 1; r < s; ++r) {
      x = constexpr_mulmod(x, x, n);
      if (x == n - 1) {
        composite = false;
        break;
      }
    }
    if (composite) return false;
  }
  return true;
}

// Normalizes any integral value into the canonical range [0, P).
// Accurately handles negative signed inputs (e.g. -1 mod 7 = 6).
template <std::uint64_t P, typename T>
constexpr std::uint64_t normalize(T v) noexcept {
  static_assert(std::is_integral_v<T>, "FieldElement value must be an integral type");
  if constexpr (std::is_signed_v<T>) {
    auto rem = v % static_cast<std::int64_t>(P);
    if (rem < 0) {
      rem += static_cast<std::int64_t>(P);
    }
    return static_cast<std::uint64_t>(rem);
  } else {
    return static_cast<std::uint64_t>(v % P);
  }
}

// Extended Euclidean Algorithm:
// Computes multiplicative inverse x of a modulo prime p such that:
//   a * x + p * y = gcd(a, p) = 1  ==>  a * x = 1 (mod p).
// Tracks remainders and Bezout coefficients until remainder reaches zero.
constexpr std::uint64_t extended_euclid_inverse(std::uint64_t a, std::uint64_t p) {
  if (a == 0) {
    throw DivisionByZeroError("Cannot compute multiplicative inverse of zero");
  }

  std::int64_t r_prev = static_cast<std::int64_t>(p);
  std::int64_t r_curr = static_cast<std::int64_t>(a);
  std::int64_t x_prev = 0;
  std::int64_t x_curr = 1;

  while (r_curr != 0) {
    std::int64_t q = r_prev / r_curr;

    std::int64_t r_next = r_prev - q * r_curr;
    r_prev = r_curr;
    r_curr = r_next;

    std::int64_t x_next = x_prev - q * x_curr;
    x_prev = x_curr;
    x_curr = x_next;
  }

  if (r_prev != 1) {
    throw std::runtime_error("Multiplicative inverse does not exist: element is not coprime to modulus");
  }

  // Normalize x_prev into [0, p)
  std::int64_t p_signed = static_cast<std::int64_t>(p);
  std::int64_t res = x_prev % p_signed;
  if (res < 0) {
    res += p_signed;
  }
  return static_cast<std::uint64_t>(res);
}

}  // namespace detail

template <std::uint64_t P>
class FieldElement {
  static_assert(P >= 2, "Field modulus P must be at least 2");
  static_assert(detail::is_prime(P), "Field modulus P must be prime");

 public:
  using value_type = std::uint64_t;

  // ---------- Construction ----------
  // Default constructor initializes to additive identity (0)
  constexpr FieldElement() noexcept : value_(0) {}

  // Explicit constructor from integer, reduced modulo P
  template <typename T,
            typename = std::enable_if_t<std::is_integral_v<T> && !std::is_same_v<std::remove_cv_t<T>, bool>>>
  constexpr explicit FieldElement(T v) noexcept
      : value_(detail::normalize<P>(v)) {}

  // Disallow boolean construction to prevent unexpected conversions
  FieldElement(bool) = delete;

  // Named constructors
  static constexpr FieldElement zero() noexcept {
    return FieldElement();
  }

  static constexpr FieldElement one() noexcept {
    FieldElement elem;
    elem.value_ = 1 % P;
    return elem;
  }

  // Construct from pre-verified canonical value in [0, P)
  static constexpr FieldElement from_canonical(value_type v) noexcept {
    assert(v < P && "Value must be in canonical range [0, P)");
    FieldElement elem;
    elem.value_ = v;
    return elem;
  }

  // ---------- Observers ----------
  static constexpr value_type modulus() noexcept {
    return P;
  }

  constexpr value_type value() const noexcept {
    return value_;
  }

  constexpr bool is_zero() const noexcept {
    return value_ == 0;
  }

  constexpr bool is_one() const noexcept {
    return value_ == 1;
  }

  // ---------- Multiplicative Inverse ----------
  // Computes a^-1 mod P using Extended Euclidean Algorithm
  constexpr FieldElement inverse() const {
    return FieldElement::from_canonical(detail::extended_euclid_inverse(value_, P));
  }

  // ---------- Unary Operators ----------
  constexpr FieldElement operator-() const noexcept {
    return value_ == 0 ? FieldElement() : FieldElement::from_canonical(P - value_);
  }

  constexpr FieldElement operator+() const noexcept {
    return *this;
  }

  // ---------- Binary Operators ----------
  friend constexpr FieldElement operator+(FieldElement lhs, FieldElement rhs) noexcept {
    std::uint64_t sum = lhs.value_ + rhs.value_;
    return FieldElement::from_canonical(sum >= P ? sum - P : sum);
  }

  friend constexpr FieldElement operator-(FieldElement lhs, FieldElement rhs) noexcept {
    return FieldElement::from_canonical(lhs.value_ >= rhs.value_ ? lhs.value_ - rhs.value_
                                                                 : lhs.value_ + P - rhs.value_);
  }

  friend constexpr FieldElement operator*(FieldElement lhs, FieldElement rhs) noexcept {
#if defined(__SIZEOF_INT128__)
    return FieldElement::from_canonical(static_cast<std::uint64_t>(
        __extension__(static_cast<unsigned __int128>(lhs.value_) * rhs.value_) % P));
#else
    return FieldElement::from_canonical((lhs.value_ * rhs.value_) % P);
#endif
  }

  friend constexpr FieldElement operator/(FieldElement lhs, FieldElement rhs) {
    if (rhs.is_zero()) {
      throw DivisionByZeroError("Division by zero in finite field");
    }
    return lhs * rhs.inverse();
  }

  // ---------- Compound Assignments ----------
  constexpr FieldElement& operator+=(FieldElement rhs) noexcept {
    *this = *this + rhs;
    return *this;
  }

  constexpr FieldElement& operator-=(FieldElement rhs) noexcept {
    *this = *this - rhs;
    return *this;
  }

  constexpr FieldElement& operator*=(FieldElement rhs) noexcept {
    *this = *this * rhs;
    return *this;
  }

  constexpr FieldElement& operator/=(FieldElement rhs) {
    *this = *this / rhs;
    return *this;
  }

  // ---------- Mixed Operations with Integers ----------
  template <typename T, typename = std::enable_if_t<std::is_integral_v<T> && !std::is_same_v<std::remove_cv_t<T>, bool>>>
  friend constexpr FieldElement operator+(FieldElement lhs, T rhs) noexcept {
    return lhs + FieldElement(rhs);
  }

  template <typename T, typename = std::enable_if_t<std::is_integral_v<T> && !std::is_same_v<std::remove_cv_t<T>, bool>>>
  friend constexpr FieldElement operator+(T lhs, FieldElement rhs) noexcept {
    return FieldElement(lhs) + rhs;
  }

  template <typename T, typename = std::enable_if_t<std::is_integral_v<T> && !std::is_same_v<std::remove_cv_t<T>, bool>>>
  friend constexpr FieldElement operator-(FieldElement lhs, T rhs) noexcept {
    return lhs - FieldElement(rhs);
  }

  template <typename T, typename = std::enable_if_t<std::is_integral_v<T> && !std::is_same_v<std::remove_cv_t<T>, bool>>>
  friend constexpr FieldElement operator-(T lhs, FieldElement rhs) noexcept {
    return FieldElement(lhs) - rhs;
  }

  template <typename T, typename = std::enable_if_t<std::is_integral_v<T> && !std::is_same_v<std::remove_cv_t<T>, bool>>>
  friend constexpr FieldElement operator*(FieldElement lhs, T rhs) noexcept {
    return lhs * FieldElement(rhs);
  }

  template <typename T, typename = std::enable_if_t<std::is_integral_v<T> && !std::is_same_v<std::remove_cv_t<T>, bool>>>
  friend constexpr FieldElement operator*(T lhs, FieldElement rhs) noexcept {
    return FieldElement(lhs) * rhs;
  }

  template <typename T, typename = std::enable_if_t<std::is_integral_v<T> && !std::is_same_v<std::remove_cv_t<T>, bool>>>
  friend constexpr FieldElement operator/(FieldElement lhs, T rhs) {
    return lhs / FieldElement(rhs);
  }

  template <typename T, typename = std::enable_if_t<std::is_integral_v<T> && !std::is_same_v<std::remove_cv_t<T>, bool>>>
  friend constexpr FieldElement operator/(T lhs, FieldElement rhs) {
    return FieldElement(lhs) / rhs;
  }

  // ---------- Comparisons ----------
  friend constexpr bool operator==(FieldElement lhs, FieldElement rhs) noexcept {
    return lhs.value_ == rhs.value_;
  }

  friend constexpr bool operator!=(FieldElement lhs, FieldElement rhs) noexcept {
    return lhs.value_ != rhs.value_;
  }

  template <typename T, typename = std::enable_if_t<std::is_integral_v<T> && !std::is_same_v<std::remove_cv_t<T>, bool>>>
  friend constexpr bool operator==(FieldElement lhs, T rhs) noexcept {
    return lhs == FieldElement(rhs);
  }

  template <typename T, typename = std::enable_if_t<std::is_integral_v<T> && !std::is_same_v<std::remove_cv_t<T>, bool>>>
  friend constexpr bool operator==(T lhs, FieldElement rhs) noexcept {
    return FieldElement(lhs) == rhs;
  }

  template <typename T, typename = std::enable_if_t<std::is_integral_v<T> && !std::is_same_v<std::remove_cv_t<T>, bool>>>
  friend constexpr bool operator!=(FieldElement lhs, T rhs) noexcept {
    return lhs != FieldElement(rhs);
  }

  template <typename T, typename = std::enable_if_t<std::is_integral_v<T> && !std::is_same_v<std::remove_cv_t<T>, bool>>>
  friend constexpr bool operator!=(T lhs, FieldElement rhs) noexcept {
    return FieldElement(lhs) != rhs;
  }

  // ---------- Stream Output ----------
  friend std::ostream& operator<<(std::ostream& os, const FieldElement& elem) {
    os << elem.value_;
    return os;
  }

 private:
  value_type value_{0};
};

}  // namespace lasc

#endif  // LASC_FIELD_ELEMENT_HPP_

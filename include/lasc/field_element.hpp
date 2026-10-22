
#ifndef LASC_FIELD_ELEMENT_HPP_
#define LASC_FIELD_ELEMENT_HPP_

#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <type_traits>

namespace lasc {

// Exception thrown when division by zero or inverse of zero is attempted.
class DivisionByZeroError : public std::runtime_error {
 public:
  explicit DivisionByZeroError(
      const std::string& msg = "Division by zero in finite field")
      : std::runtime_error(msg) {}
};

namespace detail {

// Compile-time primality test using trial division.
constexpr bool is_prime(std::uint64_t n) noexcept {
  if (n < 2) return false;
  if (n == 2 || n == 3) return true;
  if (n % 2 == 0 || n % 3 == 0) return false;

  for (std::uint64_t i = 5; i <= n / i;) {
    if (n % i == 0 || n % (i + 2) == 0) {
      return false;
    }

    // Prevent overflow when incrementing i by 6.
    if (i > (n / i) - 6) {
      break;
    }

    i += 6;
  }

  return true;
}

// Normalize signed integers into [0, P).
template <
    std::uint64_t P, typename T,
    typename std::enable_if<std::is_signed<T>::value, int>::type = 0>
constexpr std::uint64_t normalize(T v) noexcept {
  static_assert(std::is_integral<T>::value,
                "FieldElement value must be an integral type");

  const std::int64_t modulus = static_cast<std::int64_t>(P);
  const std::int64_t rem = static_cast<std::int64_t>(v % modulus);

  return static_cast<std::uint64_t>(
      rem < 0 ? rem + modulus : rem);
}

// Normalize unsigned integers into [0, P).
template <
    std::uint64_t P, typename T,
    typename std::enable_if<!std::is_signed<T>::value, int>::type = 0>
constexpr std::uint64_t normalize(T v) noexcept {
  static_assert(std::is_integral<T>::value,
                "FieldElement value must be an integral type");

  return static_cast<std::uint64_t>(v % P);
}

// Overflow-safe modular addition.
// Requires a < P, b < P, and P <= INT64_MAX.
constexpr std::uint64_t add_mod(
    std::uint64_t a, std::uint64_t b, std::uint64_t p) noexcept {
  return a >= p - b ? a - (p - b) : a + b;
}

// Overflow-safe modular multiplication.
constexpr std::uint64_t multiply_mod(
    std::uint64_t a, std::uint64_t b, std::uint64_t p) noexcept {
#if defined(__SIZEOF_INT128__)
  return static_cast<std::uint64_t>(
      (static_cast<unsigned __int128>(a) * b) % p);
#else
  std::uint64_t result = 0;
  a %= p;

  while (b > 0) {
    if (b & 1U) {
      result = add_mod(result, a, p);
    }

    b >>= 1U;

    if (b > 0) {
      a = add_mod(a, a, p);
    }
  }

  return result;
#endif
}

// Extended Euclidean Algorithm to compute a^-1 mod p.
constexpr std::uint64_t extended_euclid_inverse(
    std::uint64_t a, std::uint64_t p) {
  if (a == 0) {
    throw DivisionByZeroError(
        "Cannot compute multiplicative inverse of zero");
  }

  std::int64_t r_prev = static_cast<std::int64_t>(p);
  std::int64_t r_curr = static_cast<std::int64_t>(a);
  std::int64_t x_prev = 0;
  std::int64_t x_curr = 1;

  while (r_curr != 0) {
    const std::int64_t q = r_prev / r_curr;

    const std::int64_t r_next = r_prev - q * r_curr;
    r_prev = r_curr;
    r_curr = r_next;

    const std::int64_t x_next = x_prev - q * x_curr;
    x_prev = x_curr;
    x_curr = x_next;
  }

  if (r_prev != 1) {
    throw std::runtime_error(
        "Multiplicative inverse does not exist");
  }

  const std::int64_t modulus = static_cast<std::int64_t>(p);
  std::int64_t result = x_prev % modulus;

  if (result < 0) {
    result += modulus;
  }

  return static_cast<std::uint64_t>(result);
}

}  // namespace detail

template <std::uint64_t P>
class FieldElement {
  static_assert(P >= 2, "Field modulus P must be at least 2");
  static_assert(
      P <= static_cast<std::uint64_t>(
               std::numeric_limits<std::int64_t>::max()),
      "Field modulus P must fit in int64_t");
  static_assert(detail::is_prime(P), "Field modulus P must be prime");

 public:
  using value_type = std::uint64_t;

  // Construction.
  constexpr FieldElement() noexcept : value_(0) {}

  template <
      typename T,
      typename = std::enable_if_t<
          std::is_integral_v<T> &&
          !std::is_same_v<std::remove_cv_t<T>, bool>>>
  constexpr explicit FieldElement(T v) noexcept
      : value_(detail::normalize<P>(v)) {}

  FieldElement(bool) = delete;

  static constexpr FieldElement zero() noexcept {
    return FieldElement();
  }

  static constexpr FieldElement one() noexcept {
    return from_canonical(1 % P);
  }

  static constexpr FieldElement from_canonical(value_type v) noexcept {
    assert(v < P && "Value must be in canonical range [0, P)");
    FieldElement elem;
    elem.value_ = v;
    return elem;
  }

  // Observers.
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

  // Multiplicative inverse.
  constexpr FieldElement inverse() const {
    return from_canonical(
        detail::extended_euclid_inverse(value_, P));
  }

  // Unary operators.
  constexpr FieldElement operator-() const noexcept {
    return value_ == 0
        ? FieldElement()
        : from_canonical(P - value_);
  }

  constexpr FieldElement operator+() const noexcept {
    return *this;
  }

  // Binary arithmetic operators.
  friend constexpr FieldElement operator+(
      FieldElement lhs, FieldElement rhs) noexcept {
    return from_canonical(
        detail::add_mod(lhs.value_, rhs.value_, P));
  }

  friend constexpr FieldElement operator-(
      FieldElement lhs, FieldElement rhs) noexcept {
    return from_canonical(
        lhs.value_ >= rhs.value_
            ? lhs.value_ - rhs.value_
            : P - (rhs.value_ - lhs.value_));
  }

  friend constexpr FieldElement operator*(
      FieldElement lhs, FieldElement rhs) noexcept {
    return from_canonical(
        detail::multiply_mod(lhs.value_, rhs.value_, P));
  }

  friend constexpr FieldElement operator/(
      FieldElement lhs, FieldElement rhs) {
    if (rhs.is_zero()) {
      throw DivisionByZeroError("Division by zero in finite field");
    }
    return lhs * rhs.inverse();
  }

  // Compound assignments.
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

  // Mixed arithmetic with integers.
  template <
      typename T,
      typename = std::enable_if_t<
          std::is_integral_v<T> &&
          !std::is_same_v<std::remove_cv_t<T>, bool>>>
  friend constexpr FieldElement operator+(
      FieldElement lhs, T rhs) noexcept {
    return lhs + FieldElement(rhs);
  }

  template <
      typename T,
      typename = std::enable_if_t<
          std::is_integral_v<T> &&
          !std::is_same_v<std::remove_cv_t<T>, bool>>>
  friend constexpr FieldElement operator+(
      T lhs, FieldElement rhs) noexcept {
    return FieldElement(lhs) + rhs;
  }

  template <
      typename T,
      typename = std::enable_if_t<
          std::is_integral_v<T> &&
          !std::is_same_v<std::remove_cv_t<T>, bool>>>
  friend constexpr FieldElement operator-(
      FieldElement lhs, T rhs) noexcept {
    return lhs - FieldElement(rhs);
  }

  template <
      typename T,
      typename = std::enable_if_t<
          std::is_integral_v<T> &&
          !std::is_same_v<std::remove_cv_t<T>, bool>>>
  friend constexpr FieldElement operator-(
      T lhs, FieldElement rhs) noexcept {
    return FieldElement(lhs) - rhs;
  }

  template <
      typename T,
      typename = std::enable_if_t<
          std::is_integral_v<T> &&
          !std::is_same_v<std::remove_cv_t<T>, bool>>>
  friend constexpr FieldElement operator*(
      FieldElement lhs, T rhs) noexcept {
    return lhs * FieldElement(rhs);
  }

  template <
      typename T,
      typename = std::enable_if_t<
          std::is_integral_v<T> &&
          !std::is_same_v<std::remove_cv_t<T>, bool>>>
  friend constexpr FieldElement operator*(
      T lhs, FieldElement rhs) noexcept {
    return FieldElement(lhs) * rhs;
  }

  template <
      typename T,
      typename = std::enable_if_t<
          std::is_integral_v<T> &&
          !std::is_same_v<std::remove_cv_t<T>, bool>>>
  friend constexpr FieldElement operator/(
      FieldElement lhs, T rhs) {
    return lhs / FieldElement(rhs);
  }

  template <
      typename T,
      typename = std::enable_if_t<
          std::is_integral_v<T> &&
          !std::is_same_v<std::remove_cv_t<T>, bool>>>
  friend constexpr FieldElement operator/(
      T lhs, FieldElement rhs) {
    return FieldElement(lhs) / rhs;
  }

  // Comparisons.
  friend constexpr bool operator==(
      FieldElement lhs, FieldElement rhs) noexcept {
    return lhs.value_ == rhs.value_;
  }

  friend constexpr bool operator!=(
      FieldElement lhs, FieldElement rhs) noexcept {
    return lhs.value_ != rhs.value_;
  }

  template <
      typename T,
      typename = std::enable_if_t<
          std::is_integral_v<T> &&
          !std::is_same_v<std::remove_cv_t<T>, bool>>>
  friend constexpr bool operator==(
      FieldElement lhs, T rhs) noexcept {
    return lhs == FieldElement(rhs);
  }

  template <
      typename T,
      typename = std::enable_if_t<
          std::is_integral_v<T> &&
          !std::is_same_v<std::remove_cv_t<T>, bool>>>
  friend constexpr bool operator==(
      T lhs, FieldElement rhs) noexcept {
    return FieldElement(lhs) == rhs;
  }

  template <
      typename T,
      typename = std::enable_if_t<
          std::is_integral_v<T> &&
          !std::is_same_v<std::remove_cv_t<T>, bool>>>
  friend constexpr bool operator!=(
      FieldElement lhs, T rhs) noexcept {
    return lhs != FieldElement(rhs);
  }

  template <
      typename T,
      typename = std::enable_if_t<
          std::is_integral_v<T> &&
          !std::is_same_v<std::remove_cv_t<T>, bool>>>
  friend constexpr bool operator!=(
      T lhs, FieldElement rhs) noexcept {
    return FieldElement(lhs) != rhs;
  }

  // Stream output.
  friend std::ostream& operator<<(
      std::ostream& os, const FieldElement& elem) {
    return os << elem.value_;
  }

 private:
  value_type value_{0};
};

}  // namespace lasc

#endif  // LASC_FIELD_ELEMENT_HPP_

#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

#include "secure_addition.hpp"

int main() {
  using Field = lasc::FieldElement<17>;

  // Ordinary addition: 5 + 6 = 11 (mod 17).
  {
    const Field a(5);
    const Field b(6);
    const auto a_shares = lasc::share(a, 3);
    const auto b_shares = lasc::share(b, 3);
    const auto result_shares = lasc::secure_add(a_shares, b_shares);
    assert(result_shares.size() == 3);
    assert(lasc::reconstruct(result_shares) == a + b);
  }

  // Modular wraparound: 15 + 6 = 4 (mod 17).
  {
    const Field a(15);
    const Field b(6);
    const auto result_shares =
        lasc::secure_add(lasc::share(a, 2), lasc::share(b, 2));
    assert(lasc::reconstruct(result_shares) == Field(4));
  }

  // Adding zero leaves the represented secret unchanged.
  {
    const Field a(12);
    const Field zero(0);
    const auto result_shares =
        lasc::secure_add(lasc::share(a, 4), lasc::share(zero, 4));
    assert(lasc::reconstruct(result_shares) == a);
  }

  // Equal inputs.
  {
    const Field a(8);
    const auto result_shares =
        lasc::secure_add(lasc::share(a, 2), lasc::share(a, 2));
    assert(lasc::reconstruct(result_shares) == Field(16));
  }

  // Commutativity at the reconstructed-secret level.
  {
    const Field a(13);
    const Field b(11);
    const auto a_shares = lasc::share(a, 3);
    const auto b_shares = lasc::share(b, 3);
    const auto ab = lasc::secure_add(a_shares, b_shares);
    const auto ba = lasc::secure_add(b_shares, a_shares);
    assert(lasc::reconstruct(ab) == lasc::reconstruct(ba));
  }

  // Inputs must not be modified.
  {
    const auto a_shares = lasc::share(Field(3), 2);
    const auto b_shares = lasc::share(Field(9), 2);
    const auto original_a = a_shares;
    const auto original_b = b_shares;
    (void)lasc::secure_add(a_shares, b_shares);
    assert(a_shares == original_a);
    assert(b_shares == original_b);
  }

  // Mismatched share counts are invalid.
  {
    bool threw = false;
    try {
      (void)lasc::secure_add(lasc::share(Field(3), 2),
                             lasc::share(Field(4), 3));
    } catch (const std::invalid_argument&) {
      threw = true;
    }
    assert(threw);
  }

  // A single share per secret is invalid for this two-or-more-party API.
  {
    bool threw = false;
    try {
      (void)lasc::secure_add(std::vector<Field>{Field(3)},
                             std::vector<Field>{Field(4)});
    } catch (const std::invalid_argument&) {
      threw = true;
    }
    assert(threw);
  }

  std::cout << "Secure addition tests passed!\n";
  return 0;
}

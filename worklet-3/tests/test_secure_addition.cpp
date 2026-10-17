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

  // Vector secure addition (TC-W3-06 scenario from design review):
  // [3, 7] + [4, 1] = [7, 8] mod 97
  {
    using Field97 = lasc::FieldElement<97>;
    lasc::Vector<Field97> va(2);
    va[0] = Field97(3);
    va[1] = Field97(7);

    lasc::Vector<Field97> vb(2);
    vb[0] = Field97(4);
    vb[1] = Field97(1);

    auto va_shares = lasc::share(va, 3);
    auto vb_shares = lasc::share(vb, 3);

    auto v_sum_shares = lasc::secure_add(va_shares, vb_shares);
    assert(v_sum_shares.size() == 3);

    auto v_reconstructed = lasc::reconstruct(v_sum_shares);
    assert(v_reconstructed.size() == 2);
    assert(v_reconstructed[0] == Field97(7));
    assert(v_reconstructed[1] == Field97(8));
    std::cout << "Vector secure addition passed: [3, 7] + [4, 1] = [7, 8] mod 97\n";

    // Vector length mismatch error (TC-W3-15)
    lasc::Vector<Field97> v_mismatch(3);
    auto vm_shares = lasc::share(v_mismatch, 3);
    bool threw_dim = false;
    try {
      (void)lasc::secure_add(va_shares, vm_shares);
    } catch (const lasc::VectorDimensionError&) {
      threw_dim = true;
    }
    assert(threw_dim);
  }

  // Matrix secure addition
  {
    using Field97 = lasc::FieldElement<97>;
    lasc::Matrix<Field97> ma(2, 2);
    ma(0, 0) = Field97(1); ma(0, 1) = Field97(2);
    ma(1, 0) = Field97(3); ma(1, 1) = Field97(4);

    lasc::Matrix<Field97> mb(2, 2);
    mb(0, 0) = Field97(10); mb(0, 1) = Field97(20);
    mb(1, 0) = Field97(30); mb(1, 1) = Field97(40);

    auto ma_shares = lasc::share(ma, 3);
    auto mb_shares = lasc::share(mb, 3);

    auto m_sum_shares = lasc::secure_add(ma_shares, mb_shares);
    auto m_reconstructed = lasc::reconstruct(m_sum_shares);

    assert(m_reconstructed.rows() == 2 && m_reconstructed.cols() == 2);
    assert(m_reconstructed(0, 0) == Field97(11));
    assert(m_reconstructed(0, 1) == Field97(22));
    assert(m_reconstructed(1, 0) == Field97(33));
    assert(m_reconstructed(1, 1) == Field97(44));
    std::cout << "Matrix secure addition passed for 2x2 matrices mod 97\n";
  }

  std::cout << "Secure addition tests passed!\n";
  return 0;
}

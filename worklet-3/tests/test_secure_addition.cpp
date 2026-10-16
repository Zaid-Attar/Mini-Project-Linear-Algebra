#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

#include "secure_addition.hpp"

using namespace std;
using namespace lasc;

int main() {
  using Field = FieldElement<17>;

  {
    const Field a(5);
    const Field b(6);
    const auto a_shares = share(a, 3);
    const auto b_shares = share(b, 3);
    const auto result_shares = secure_add(a_shares, b_shares);
    assert(result_shares.size() == 3);
    assert(reconstruct(result_shares) == a + b);
  }

  {
    const Field a(15);
    const Field b(6);
    const auto result_shares =
        secure_add(share(a, 2), share(b, 2));
    assert(reconstruct(result_shares) == Field(4));
  }

  {
    const Field a(12);
    const Field zero(0);
    const auto result_shares =
        secure_add(share(a, 4), share(zero, 4));
    assert(reconstruct(result_shares) == a);
  }

  {
    const Field a(8);
    const auto result_shares =
        secure_add(share(a, 2), share(a, 2));
    assert(reconstruct(result_shares) == Field(16));
  }

  {
    const Field a(13);
    const Field b(11);
    const auto a_shares = share(a, 3);
    const auto b_shares = share(b, 3);
    const auto ab = secure_add(a_shares, b_shares);
    const auto ba = secure_add(b_shares, a_shares);
    assert(reconstruct(ab) == reconstruct(ba));
  }

  {
    const auto a_shares = share(Field(3), 2);
    const auto b_shares = share(Field(9), 2);
    const auto original_a = a_shares;
    const auto original_b = b_shares;
    (void)secure_add(a_shares, b_shares);
    assert(a_shares == original_a);
    assert(b_shares == original_b);
  }

  {
    bool threw = false;
    try {
      (void)secure_add(share(Field(3), 2),
                       share(Field(4), 3));
    } catch (const invalid_argument&) {
      threw = true;
    }
    assert(threw);
  }

  {
    bool threw = false;
    try {
      (void)secure_add(vector<Field>{Field(3)},
                       vector<Field>{Field(4)});
    } catch (const invalid_argument&) {
      threw = true;
    }
    assert(threw);
  }

  {
    using Field97 = FieldElement<97>;
    Vector<Field97> va(2);
    va[0] = Field97(3);
    va[1] = Field97(7);

    Vector<Field97> vb(2);
    vb[0] = Field97(4);
    vb[1] = Field97(1);

    auto va_shares = share(va, 3);
    auto vb_shares = share(vb, 3);

    auto v_sum_shares = secure_add(va_shares, vb_shares);
    assert(v_sum_shares.size() == 3);

    auto v_reconstructed = reconstruct(v_sum_shares);
    assert(v_reconstructed.size() == 2);
    assert(v_reconstructed[0] == Field97(7));
    assert(v_reconstructed[1] == Field97(8));
    cout << "Vector secure addition passed: [3, 7] + [4, 1] = [7, 8] mod 97\n";

    Vector<Field97> v_mismatch(3);
    auto vm_shares = share(v_mismatch, 3);
    bool threw_dim = false;
    try {
      (void)secure_add(va_shares, vm_shares);
    } catch (const VectorDimensionError&) {
      threw_dim = true;
    }
    assert(threw_dim);
  }

  {
    using Field97 = FieldElement<97>;
    Matrix<Field97> ma(2, 2);
    ma(0, 0) = Field97(1); ma(0, 1) = Field97(2);
    ma(1, 0) = Field97(3); ma(1, 1) = Field97(4);

    Matrix<Field97> mb(2, 2);
    mb(0, 0) = Field97(10); mb(0, 1) = Field97(20);
    mb(1, 0) = Field97(30); mb(1, 1) = Field97(40);

    auto ma_shares = share(ma, 3);
    auto mb_shares = share(mb, 3);

    auto m_sum_shares = secure_add(ma_shares, mb_shares);
    auto m_reconstructed = reconstruct(m_sum_shares);

    assert(m_reconstructed.rows() == 2 && m_reconstructed.cols() == 2);
    assert(m_reconstructed(0, 0) == Field97(11));
    assert(m_reconstructed(0, 1) == Field97(22));
    assert(m_reconstructed(1, 0) == Field97(33));
    assert(m_reconstructed(1, 1) == Field97(44));
    cout << "Matrix secure addition passed for 2x2 matrices mod 97\n";
  }

  cout << "Secure addition tests passed!\n";
  return 0;
}

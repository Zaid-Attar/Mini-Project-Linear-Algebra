#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

#include "secret_sharing.hpp"

using namespace std;
using namespace lasc;

int main() {
  using Field = FieldElement<17>;

  cout << "--- 1. Scalar Secret Sharing & Reconstruction ---\n";
  {
    Field secret(10);
    auto shares = share(secret, 3);
    assert(shares.size() == 3);

    Field reconstructed = reconstruct(shares);
    assert(reconstructed == secret);

    cout << "Secret: " << secret << "\nShares: ";
    for (const auto& s : shares) cout << s << ' ';
    cout << "\nReconstructed: " << reconstructed << '\n';

    for (uint64_t val : {0ULL, 16ULL}) {
      Field edge_sec(val);
      auto edge_shares = share(edge_sec, 4);
      assert(reconstruct(edge_shares) == edge_sec);
    }

    Field min_party_sec(7);
    auto min_shares = share(min_party_sec, 2);
    assert(min_shares.size() == 2);
    assert(reconstruct(min_shares) == min_party_sec);

    bool share_error = false;
    try {
      share(secret, 1);
    } catch (const invalid_argument&) {
      share_error = true;
    }
    assert(share_error);

    bool reconstruct_error = false;
    try {
      vector<Field> empty_shares;
      reconstruct(empty_shares);
    } catch (const invalid_argument&) {
      reconstruct_error = true;
    }
    assert(reconstruct_error);
  }

  cout << "\n--- 2. Vector Secret Sharing & Reconstruction ---\n";
  {
    Vector<Field> secret_vec(3);
    secret_vec[0] = Field(3);
    secret_vec[1] = Field(7);
    secret_vec[2] = Field(12);

    auto vec_shares = share(secret_vec, 3);
    assert(vec_shares.size() == 3);
    for (const auto& sv : vec_shares) {
      assert(sv.size() == 3);
    }

    auto recon_vec = reconstruct(vec_shares);
    assert(recon_vec.size() == secret_vec.size());
    for (size_t i = 0; i < secret_vec.size(); ++i) {
      assert(recon_vec[i] == secret_vec[i]);
    }
    cout << "Vector reconstruction matches plaintext: [3, 7, 12]\n";

    bool vec_share_err = false;
    try {
      share(secret_vec, 1);
    } catch (const invalid_argument&) {
      vec_share_err = true;
    }
    assert(vec_share_err);

    bool vec_recon_err = false;
    try {
      vector<Vector<Field>> empty_vec_shares;
      reconstruct(empty_vec_shares);
    } catch (const invalid_argument&) {
      vec_recon_err = true;
    }
    assert(vec_recon_err);
  }

  cout << "\n--- 3. Matrix Secret Sharing & Reconstruction ---\n";
  {
    Matrix<Field> secret_mat(2, 2);
    secret_mat(0, 0) = Field(1);
    secret_mat(0, 1) = Field(2);
    secret_mat(1, 0) = Field(3);
    secret_mat(1, 1) = Field(4);

    auto mat_shares = share(secret_mat, 4);
    assert(mat_shares.size() == 4);
    for (const auto& sm : mat_shares) {
      assert(sm.rows() == 2 && sm.cols() == 2);
    }

    auto recon_mat = reconstruct(mat_shares);
    assert(recon_mat.rows() == 2 && recon_mat.cols() == 2);
    for (size_t r = 0; r < 2; ++r) {
      for (size_t c = 0; c < 2; ++c) {
        assert(recon_mat(r, c) == secret_mat(r, c));
      }
    }
    cout << "Matrix reconstruction matches plaintext 2x2 matrix.\n";
  }

  cout << "\nAll secret sharing and reconstruction tests passed successfully!\n";
  return 0;
}
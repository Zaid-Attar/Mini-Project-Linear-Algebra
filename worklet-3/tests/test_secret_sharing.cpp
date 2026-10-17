#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

#include "secret_sharing.hpp"

int main() {
  using Field = lasc::FieldElement<17>;

  std::cout << "--- 1. Scalar Secret Sharing & Reconstruction ---\n";
  {
    Field secret(10);
    auto shares = lasc::share(secret, 3);
    assert(shares.size() == 3);

    Field reconstructed = lasc::reconstruct(shares);
    assert(reconstructed == secret);

    std::cout << "Secret: " << secret << "\nShares: ";
    for (const auto& s : shares) std::cout << s << ' ';
    std::cout << "\nReconstructed: " << reconstructed << '\n';

    // Edge values: 0 and P-1
    for (uint64_t val : {0ULL, 16ULL}) {
      Field edge_sec(val);
      auto edge_shares = lasc::share(edge_sec, 4);
      assert(lasc::reconstruct(edge_shares) == edge_sec);
    }

    // Boundary n = 2 (minimum allowed parties)
    Field min_party_sec(7);
    auto min_shares = lasc::share(min_party_sec, 2);
    assert(min_shares.size() == 2);
    assert(lasc::reconstruct(min_shares) == min_party_sec);

    // Invalid share count (< 2)
    bool share_error = false;
    try {
      lasc::share(secret, 1);
    } catch (const std::invalid_argument&) {
      share_error = true;
    }
    assert(share_error);

    // Reconstruct with empty share vector
    bool reconstruct_error = false;
    try {
      std::vector<Field> empty_shares;
      lasc::reconstruct(empty_shares);
    } catch (const std::invalid_argument&) {
      reconstruct_error = true;
    }
    assert(reconstruct_error);
  }

  std::cout << "\n--- 2. Vector Secret Sharing & Reconstruction ---\n";
  {
    lasc::Vector<Field> secret_vec(3);
    secret_vec[0] = Field(3);
    secret_vec[1] = Field(7);
    secret_vec[2] = Field(12);

    auto vec_shares = lasc::share(secret_vec, 3);
    assert(vec_shares.size() == 3);
    for (const auto& sv : vec_shares) {
      assert(sv.size() == 3);
    }

    auto recon_vec = lasc::reconstruct(vec_shares);
    assert(recon_vec.size() == secret_vec.size());
    for (std::size_t i = 0; i < secret_vec.size(); ++i) {
      assert(recon_vec[i] == secret_vec[i]);
    }
    std::cout << "Vector reconstruction matches plaintext: [3, 7, 12]\n";

    // Invalid share count
    bool vec_share_err = false;
    try {
      lasc::share(secret_vec, 1);
    } catch (const std::invalid_argument&) {
      vec_share_err = true;
    }
    assert(vec_share_err);

    // Empty vector shares reconstruct error
    bool vec_recon_err = false;
    try {
      std::vector<lasc::Vector<Field>> empty_vec_shares;
      lasc::reconstruct(empty_vec_shares);
    } catch (const std::invalid_argument&) {
      vec_recon_err = true;
    }
    assert(vec_recon_err);
  }

  std::cout << "\n--- 3. Matrix Secret Sharing & Reconstruction ---\n";
  {
    lasc::Matrix<Field> secret_mat(2, 2);
    secret_mat(0, 0) = Field(1);
    secret_mat(0, 1) = Field(2);
    secret_mat(1, 0) = Field(3);
    secret_mat(1, 1) = Field(4);

    auto mat_shares = lasc::share(secret_mat, 4);
    assert(mat_shares.size() == 4);
    for (const auto& sm : mat_shares) {
      assert(sm.rows() == 2 && sm.cols() == 2);
    }

    auto recon_mat = lasc::reconstruct(mat_shares);
    assert(recon_mat.rows() == 2 && recon_mat.cols() == 2);
    for (std::size_t r = 0; r < 2; ++r) {
      for (std::size_t c = 0; c < 2; ++c) {
        assert(recon_mat(r, c) == secret_mat(r, c));
      }
    }
    std::cout << "Matrix reconstruction matches plaintext 2x2 matrix.\n";
  }

  std::cout << "\nAll secret sharing and reconstruction tests passed successfully!\n";
  return 0;
}
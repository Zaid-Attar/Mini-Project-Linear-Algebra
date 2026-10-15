#include <cassert>
#include <iostream>
#include <vector>

#include "secret_sharing.hpp"

using std::cout;

int main() {
  using Field = lasc::FieldElement<17>;

  Field secret(10);

  // Create 3 additive shares.
  auto shares = lasc::share(secret, 3);

  // Verify that exactly 3 shares were created.
  assert(shares.size() == 3);

  // Reconstruct the secret from the shares.
  Field reconstructed = lasc::reconstruct(shares);

  // Reconstruction must recover the original secret.
  assert(reconstructed == secret);

  cout << "Secret: " << secret << '\n';

  cout << "Shares: ";
  for (const auto& s : shares) {
    cout << s << ' ';
  }
  cout << '\n';

  cout << "Reconstructed: " << reconstructed << '\n';

  cout << "Secret sharing and reconstruction test passed!\n";

  return 0;
}
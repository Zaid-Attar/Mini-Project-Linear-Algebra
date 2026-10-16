#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

#include "secret_sharing.hpp"

int main() {
  using Field = lasc::FieldElement<17>;

  Field secret(10);

  // Create 3 additive shares.
  auto shares = lasc::share(secret, 3);

  assert(shares.size() == 3);

  // Reconstruct using the Worklet 3 function.
  Field reconstructed = lasc::reconstruct(shares);

  assert(reconstructed == secret);

  std::cout << "Secret: " << secret << '\n';

  std::cout << "Shares: ";
  for (const auto& s : shares) {
    std::cout << s << ' ';
  }
  std::cout << '\n';

  std::cout << "Reconstructed secret: "
            << reconstructed << '\n';

  // Test invalid share count.
  bool share_error = false;

  try {
    lasc::share(secret, 1);
  } catch (const std::invalid_argument&) {
    share_error = true;
  }

  assert(share_error);

  // Test reconstruction with zero shares.
  bool reconstruct_error = false;

  try {
    std::vector<Field> empty_shares;
    lasc::reconstruct(empty_shares);
  } catch (const std::invalid_argument&) {
    reconstruct_error = true;
  }

  assert(reconstruct_error);

  std::cout << "Secret sharing and reconstruction tests passed!\n";

  return 0;
}
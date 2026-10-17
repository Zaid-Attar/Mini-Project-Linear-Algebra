#include <iomanip>
#include <iostream>
#include <vector>

#include "lasc.hpp"

// ============================================================================
// Privacy-Preserving Customer Similarity Demonstration
// Based on Mini Project Problem Statement (Mane Sir / Review Guidelines)
//
// Scenario:
// Two companies want to measure similarity between their customer feature vectors
// without revealing their private customer data to each other.
//
// Company A: Vector [3, 7, 2]
// Company B: Vector [4, 1, 5]
//
// Target: Compute Similarity Score = Inner Product A . B
// Plaintext: (3 * 4) + (7 * 1) + (2 * 5) = 12 + 7 + 10 = 29
// ============================================================================

int main() {
  using Field = lasc::FieldElement<97>;

  std::cout << "===============================================================\n";
  std::cout << "   SECURE COMPUTATION: PRIVACY-PRESERVING SIMILARITY SCORE     \n";
  std::cout << "===============================================================\n\n";

  // 1. Plaintext setup (kept local and private to each company)
  lasc::Vector<Field> company_A(3);
  company_A[0] = Field(3);
  company_A[1] = Field(7);
  company_A[2] = Field(2);

  lasc::Vector<Field> company_B(3);
  company_B[0] = Field(4);
  company_B[1] = Field(1);
  company_B[2] = Field(5);

  std::cout << "[Step 1] Private Inputs (Known only to respective parties):\n";
  std::cout << "  Company A Vector: [3, 7, 2]\n";
  std::cout << "  Company B Vector: [4, 1, 5]\n";
  std::cout << "  Finite Field: GF(97)\n\n";

  // 2. Secret Sharing across n = 3 semi-honest computation parties
  const std::size_t num_parties = 3;
  std::cout << "[Step 2] Additive Secret Sharing across " << num_parties << " computation parties:\n";

  auto shares_A = lasc::share(company_A, num_parties);
  auto shares_B = lasc::share(company_B, num_parties);

  for (std::size_t i = 0; i < num_parties; ++i) {
    std::cout << "  Party " << i << " Share A: ["
              << shares_A[i][0] << ", " << shares_A[i][1] << ", " << shares_A[i][2] << "]\n";
    std::cout << "  Party " << i << " Share B: ["
              << shares_B[i][0] << ", " << shares_B[i][1] << ", " << shares_B[i][2] << "]\n";
  }
  std::cout << "  -> Notice: Each share in isolation looks like random uniform noise.\n";
  std::cout << "     No single party learns anything about the original vectors.\n\n";

  // 3. Secure Inner Product Computation using Beaver Triples
  std::cout << "[Step 3] Computing Private Inner Product directly on shares...\n";
  Field secure_similarity_score = lasc::private_inner_product(shares_A, shares_B);

  std::cout << "  -> Secure dot product completed.\n";
  std::cout << "  -> Reconstructed Similarity Score: " << secure_similarity_score << "\n\n";

  // 4. Verification against plaintext computation
  std::cout << "[Step 4] Independent Plaintext Verification:\n";
  Field expected_score = (Field(3)*Field(4)) + (Field(7)*Field(1)) + (Field(2)*Field(5));
  std::cout << "  Plaintext Formula: (3 * 4) + (7 * 1) + (2 * 5) = 12 + 7 + 10 = "
            << expected_score << "\n";

  bool verified = lasc::verify(secure_similarity_score, expected_score, true, "Company Similarity");
  std::cout << "  Verification Status: " << (verified ? "MATCH [SUCCESS]" : "MISMATCH") << '\n';

  std::cout << "\n===============================================================\n";
  std::cout << "   DEMO COMPLETED: SIMILARITY COMPUTED WITH ZERO DATA LEAKAGE   \n";
  std::cout << "===============================================================\n";

  return 0;
}

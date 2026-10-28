#include "lasc_adapter/lasc_service.hpp"
#include "lasc.hpp"
#include <chrono>

namespace lasc::demo {

AnalysisResult LascService::runPrivateInnerProduct(
    const std::vector<uint64_t>& bank_a_vec,
    const std::vector<uint64_t>& bank_b_vec,
    std::size_t num_parties,
    uint64_t threshold) {
  constexpr uint64_t P = 97; // Demonstration prime field GF(97)
  using Field = lasc::FieldElement<P>;

  auto start_time = std::chrono::high_resolution_clock::now();

  const std::size_t len = bank_a_vec.size();
  lasc::Vector<Field> vecA(len);
  lasc::Vector<Field> vecB(len);

  for (std::size_t i = 0; i < len; ++i) {
    vecA[i] = Field(bank_a_vec[i]);
    vecB[i] = Field(bank_b_vec[i]);
  }

  // 1. Generate additive secret shares across N parties
  // Va_shares[i] is Party i's share vector of vecA
  auto va_shares = lasc::share(vecA, num_parties);
  auto vb_shares = lasc::share(vecB, num_parties);

  // 2. Perform Beaver-triple private inner product directly on shares
  // Reveals ONLY the final scalar sum
  Field secure_dot = lasc::private_inner_product(va_shares, vb_shares);

  // 3. Independent Plaintext Expected Calculation (Trusted Test/Demo Baseline)
  Field plain_expected = Field::zero();
  for (std::size_t i = 0; i < len; ++i) {
    plain_expected += (vecA[i] * vecB[i]);
  }

  // 4. LASC Verifier Component check
  bool match = lasc::Verifier<P>::verify(
      secure_dot, plain_expected, false, "Cross-Bank Fraud Risk Scoring");

  auto end_time = std::chrono::high_resolution_clock::now();
  auto elapsed_us = std::chrono::duration_cast<std::chrono::microseconds>(
      end_time - start_time).count();

  AnalysisResult res;
  res.computation_type = "private_inner_product";
  res.field_modulus = P;
  res.secure_result = secure_dot.value();
  res.expected_plaintext = plain_expected.value();
  res.verification.performed = true;
  res.verification.matches_plaintext = match;
  res.verification.details = match ? "Mathematical proof matches plaintext (100% Correct)"
                                   : "Verification mismatch detected";
  res.threshold = threshold;
  res.risk_level = (res.secure_result >= threshold) ? "ELEVATED_RISK" : "LOW_RISK";
  res.execution_time_us = elapsed_us;
  res.parties_count = num_parties;
  res.vector_dimension = len;

  return res;
}

AnalysisResult LascService::runSecureAddition(
    const std::vector<uint64_t>& vec_a,
    const std::vector<uint64_t>& vec_b,
    std::size_t num_parties) {
  constexpr uint64_t P = 97;
  using Field = lasc::FieldElement<P>;

  auto start_time = std::chrono::high_resolution_clock::now();

  const std::size_t len = vec_a.size();
  lasc::Vector<Field> a(len);
  lasc::Vector<Field> b(len);

  for (std::size_t i = 0; i < len; ++i) {
    a[i] = Field(vec_a[i]);
    b[i] = Field(vec_b[i]);
  }

  auto a_shares = lasc::share(a, num_parties);
  auto b_shares = lasc::share(b, num_parties);

  auto sum_shares = lasc::secure_add(a_shares, b_shares);
  auto reconstructed = lasc::reconstruct(sum_shares);

  // Compute scalar sum of coordinates
  Field secure_scalar = Field::zero();
  Field plain_expected = Field::zero();
  for (std::size_t i = 0; i < len; ++i) {
    secure_scalar += reconstructed[i];
    plain_expected += (a[i] + b[i]);
  }

  bool match = lasc::Verifier<P>::verify(
      secure_scalar, plain_expected, false, "Secure Addition Verifier");

  auto end_time = std::chrono::high_resolution_clock::now();
  auto elapsed_us = std::chrono::duration_cast<std::chrono::microseconds>(
      end_time - start_time).count();

  AnalysisResult res;
  res.computation_type = "secure_addition";
  res.field_modulus = P;
  res.secure_result = secure_scalar.value();
  res.expected_plaintext = plain_expected.value();
  res.verification.performed = true;
  res.verification.matches_plaintext = match;
  res.verification.details = match ? "Addition reconstructed and verified" : "Addition mismatch";
  res.threshold = 35;
  res.risk_level = (res.secure_result >= 35) ? "ELEVATED_RISK" : "LOW_RISK";
  res.execution_time_us = elapsed_us;
  res.parties_count = num_parties;
  res.vector_dimension = len;

  return res;
}

bool LascService::testVerifierMismatchDetection() {
  constexpr uint64_t P = 97;
  using Field = lasc::FieldElement<P>;

  Field secure_value(49);
  Field corrupted_expected(90); // Deliberately corrupted value

  // Should return false
  return !lasc::Verifier<P>::verify(secure_value, corrupted_expected, false, "Negative Test");
}

} // namespace lasc::demo

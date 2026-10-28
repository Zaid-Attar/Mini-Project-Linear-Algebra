#ifndef LASC_DEMO_DOMAIN_ANALYSIS_RESULT_HPP_
#define LASC_DEMO_DOMAIN_ANALYSIS_RESULT_HPP_

#include <cstdint>
#include <string>

namespace lasc::demo {

struct VerificationInfo {
  bool performed = false;
  bool matches_plaintext = false;
  std::string details;
};

struct AnalysisResult {
  std::string computation_type = "private_inner_product";
  uint64_t field_modulus = 97;
  
  // Reconstructed secure computation result (finite field scalar)
  uint64_t secure_result = 0;
  
  // Plaintext expected result for trusted demonstration / testing comparison
  uint64_t expected_plaintext = 0;
  
  // Verifier check output
  VerificationInfo verification;
  
  // Teaching/illustrative interpretation
  uint64_t threshold = 35;
  std::string risk_level = "LOW_RISK"; // "LOW_RISK" or "ELEVATED_RISK"
  std::string disclaimer = "Illustrative academic indicator only; not a validated fraud decision.";
  
  std::uint64_t execution_time_us = 0;
  std::size_t parties_count = 0;
  std::size_t vector_dimension = 0;
};

} // namespace lasc::demo

#endif // LASC_DEMO_DOMAIN_ANALYSIS_RESULT_HPP_

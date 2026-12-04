#ifndef LASC_DEMO_LASC_ADAPTER_LASC_SERVICE_HPP_
#define LASC_DEMO_LASC_ADAPTER_LASC_SERVICE_HPP_

#include <cstdint>
#include <vector>
#include <string>
#include "domain/analysis_result.hpp"

namespace lasc::demo {

class LascService {
 public:
  explicit LascService(uint64_t modulus = 97) : modulus_(modulus) {}

  // Run private inner product between Bank A features and Bank B weights across N parties
  AnalysisResult runPrivateInnerProduct(
      const std::vector<uint64_t>& bank_a_vec,
      const std::vector<uint64_t>& bank_b_vec,
      std::size_t num_parties,
      uint64_t threshold = 35);

  // Run secure addition of two vectors across N parties
  AnalysisResult runSecureAddition(
      const std::vector<uint64_t>& vec_a,
      const std::vector<uint64_t>& vec_b,
      std::size_t num_parties);

  // Verifier mismatch test (deliberately corrupts plaintext to prove verifier catches discrepancies)
  bool testVerifierMismatchDetection();

 private:
  uint64_t modulus_ = 97;
};

} // namespace lasc::demo

#endif // LASC_DEMO_LASC_ADAPTER_LASC_SERVICE_HPP_

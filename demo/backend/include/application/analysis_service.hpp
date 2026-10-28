#ifndef LASC_DEMO_APPLICATION_ANALYSIS_SERVICE_HPP_
#define LASC_DEMO_APPLICATION_ANALYSIS_SERVICE_HPP_

#include <string>
#include <vector>
#include "domain/transaction.hpp"

namespace lasc::demo {

class AnalysisService {
 public:
  // Validate raw transaction according to documented rules:
  // amount >= 0, usual_amount > 0, transactions_last_hour >= 0
  static bool validateTransaction(const RawTransaction& tx, std::string& out_error);

  // Computes deterministic feature vector:
  // - amount_anomaly: min(floor(amount / usual_amount), 10)
  // - frequency: min(transactions_last_hour, 10)
  // - new_recipient: 1 if true, 0 if false
  static FeatureVector extractFeatures(const RawTransaction& tx);

  // Validates a vector of weights or custom inputs
  static bool validateVector(const std::vector<uint64_t>& vec, std::size_t expected_len, uint64_t modulus, std::string& out_error);
};

} // namespace lasc::demo

#endif // LASC_DEMO_APPLICATION_ANALYSIS_SERVICE_HPP_

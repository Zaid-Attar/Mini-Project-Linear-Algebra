#include "application/analysis_service.hpp"
#include <cmath>

namespace lasc::demo {

bool AnalysisService::validateTransaction(const RawTransaction& tx, std::string& out_error) {
  if (tx.usual_amount <= 0.0) {
    out_error = "usual_amount must be strictly greater than zero";
    return false;
  }
  if (tx.amount < 0.0) {
    out_error = "amount must be non-negative";
    return false;
  }
  if (tx.transactions_last_hour < 0) {
    out_error = "transactions_last_hour must be non-negative";
    return false;
  }
  return true;
}

FeatureVector AnalysisService::extractFeatures(const RawTransaction& tx) {
  return engineer_features(tx);
}

bool AnalysisService::validateVector(
    const std::vector<uint64_t>& vec,
    std::size_t expected_len,
    uint64_t modulus,
    std::string& out_error) {
  if (vec.size() != expected_len) {
    out_error = "Vector length must be exactly " + std::to_string(expected_len);
    return false;
  }
  for (std::size_t i = 0; i < vec.size(); ++i) {
    if (vec[i] >= modulus) {
      out_error = "Vector element at index " + std::to_string(i) +
                  " exceeds field modulus " + std::to_string(modulus);
      return false;
    }
  }
  return true;
}

} // namespace lasc::demo

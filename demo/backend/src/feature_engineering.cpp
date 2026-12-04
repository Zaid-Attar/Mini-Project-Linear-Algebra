#include "domain/transaction.hpp"
#include <cmath>
#include <algorithm>
#include <stdexcept>

namespace lasc::demo {

FeatureVector engineer_features(const RawTransaction& tx) {
  if (tx.usual_amount <= 0.0) {
    throw std::invalid_argument("usual_amount must be strictly greater than zero");
  }
  if (tx.amount < 0.0) {
    throw std::invalid_argument("amount must be non-negative");
  }
  if (tx.transactions_last_hour < 0) {
    throw std::invalid_argument("transactions_last_hour must be non-negative");
  }

  FeatureVector fv;
  
  // Rule 1: Amount anomaly = min(floor(amount / usual_amount), 10)
  double ratio = std::floor(tx.amount / tx.usual_amount);
  if (ratio < 0.0) ratio = 0.0;
  uint64_t ratio_u = static_cast<uint64_t>(ratio);
  fv.amount_anomaly = std::min<uint64_t>(ratio_u, 10ULL);

  // Rule 2: Frequency = min(transactions_last_hour, 10)
  uint64_t freq_u = static_cast<uint64_t>(tx.transactions_last_hour);
  fv.frequency = std::min<uint64_t>(freq_u, 10ULL);

  // Rule 3: New recipient = 1 for Yes, 0 for No
  fv.new_recipient = tx.new_recipient ? 1ULL : 0ULL;

  return fv;
}

} // namespace lasc::demo

#ifndef LASC_DEMO_DOMAIN_TRANSACTION_HPP_
#define LASC_DEMO_DOMAIN_TRANSACTION_HPP_

#include <cstdint>
#include <string>
#include <vector>

namespace lasc::demo {

struct RawTransaction {
  std::string transaction_id;
  double amount = 0.0;
  double usual_amount = 0.0;
  int64_t transactions_last_hour = 0;
  bool new_recipient = false;
};

struct FeatureVector {
  // Amount anomaly feature = min(floor(amount / usual_amount), 10)
  uint64_t amount_anomaly = 0;
  // Frequency feature = min(transactions_last_hour, 10)
  uint64_t frequency = 0;
  // New-recipient feature = 1 for Yes, 0 for No
  uint64_t new_recipient = 0;

  std::vector<uint64_t> to_vector() const {
    return {amount_anomaly, frequency, new_recipient};
  }
};

// Feature engineering transformation function declaration
FeatureVector engineer_features(const RawTransaction& tx);

} // namespace lasc::demo

#endif // LASC_DEMO_DOMAIN_TRANSACTION_HPP_

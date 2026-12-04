#ifndef LASC_DEMO_UPLOAD_BATCH_JOB_HPP_
#define LASC_DEMO_UPLOAD_BATCH_JOB_HPP_

#include <cstdint>
#include <string>
#include <vector>
#include "domain/transaction.hpp"

namespace lasc::demo {

struct BatchRecordResult {
  std::string transaction_id;
  std::vector<uint64_t> features;
  uint64_t secure_result = 0;
  uint64_t expected_plaintext = 0;
  bool verified = false;
  std::string risk_level;
};

struct BatchJob {
  std::string job_id;
  std::string session_id;
  std::string participant_id;
  std::string upload_id;
  std::string status = "queued"; // "queued", "processing", "completed", "failed"
  
  std::size_t records_total = 0;
  std::size_t records_processed = 0;
  
  std::vector<RawTransaction> accepted_transactions;
  std::vector<BatchRecordResult> results;
  
  std::size_t elevated_risk_count = 0;
  std::size_t low_risk_count = 0;
  std::size_t verifications_passed = 0;
  
  std::uint64_t created_at = 0;
  std::uint64_t completed_at = 0;
  std::string error_message;
};

} // namespace lasc::demo

#endif // LASC_DEMO_UPLOAD_BATCH_JOB_HPP_

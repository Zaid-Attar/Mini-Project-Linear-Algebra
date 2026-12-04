#include "upload/upload_service.hpp"
#include "upload/csv_parser.hpp"
#include "upload/json_parser.hpp"
#include "application/analysis_service.hpp"
#include <random>
#include <chrono>

namespace lasc::demo {

std::string UploadService::generateUploadId() {
  static const char charset[] = "0123456789abcdef";
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<std::size_t> dis(0, sizeof(charset) - 2);
  std::string s = "upl_";
  for (int i = 0; i < 8; ++i) s += charset[dis(gen)];
  return s;
}

std::string UploadService::generateJobId() {
  static const char charset[] = "0123456789abcdef";
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<std::size_t> dis(0, sizeof(charset) - 2);
  std::string s = "job_";
  for (int i = 0; i < 8; ++i) s += charset[dis(gen)];
  return s;
}

ValidationReport UploadService::processUpload(
    const std::string& session_id,
    const std::string& participant_id,
    const std::string& file_content,
    const std::string& format_hint) {
  ValidationReport report;
  report.upload_id = generateUploadId();

  auto session_opt = store_->getSession(session_id);
  if (!session_opt) {
    report.status = "rejected";
    report.errors.push_back({0, "session", "Session not found"});
    return report;
  }
  if (session_opt->status == SessionStatus::CLOSED) {
    report.status = "rejected";
    report.errors.push_back({0, "session", "Session is closed"});
    return report;
  }

  // Detect format if not provided
  std::string fmt = format_hint;
  if (fmt.empty()) {
    auto first_char = file_content.find_first_not_of(" \t\r\n");
    if (first_char != std::string::npos &&
        (file_content[first_char] == '{' || file_content[first_char] == '[')) {
      fmt = "json";
    } else {
      fmt = "csv";
    }
  }

  std::vector<RawTransaction> accepted;
  if (fmt == "json") {
    report = JsonParser::parse(file_content, accepted);
  } else {
    report = CsvParser::parse(file_content, accepted);
  }
  report.upload_id = generateUploadId();

  // Save report
  store_->saveUploadReport(report);

  // If there are accepted records, prepare batch job
  if (!accepted.empty()) {
    BatchJob job;
    job.job_id = generateJobId();
    job.session_id = session_id;
    job.participant_id = participant_id;
    job.upload_id = report.upload_id;
    job.status = "queued";
    job.records_total = accepted.size();
    job.records_processed = 0;
    job.accepted_transactions = accepted;
    job.created_at = std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    store_->saveBatchJob(job);
  }

  return report;
}

std::optional<BatchJob> UploadService::confirmBatchJob(
    const std::string& session_id,
    const std::string& upload_id,
    const std::vector<uint64_t>& weights) {
  auto session_opt = store_->getSession(session_id);
  if (!session_opt) return std::nullopt;

  auto job_opt = store_->getBatchJobByUploadId(upload_id);
  if (!job_opt) return std::nullopt;

  BatchJob job = *job_opt;
  job.status = "processing";
  store_->updateBatchJob(job);

  std::vector<uint64_t> model_weights = weights.empty() ? std::vector<uint64_t>{2, 3, 5} : weights;
  std::size_t num_parties = session_opt->participant_count >= 2 ? session_opt->participant_count : 2;

  job.results.clear();
  job.elevated_risk_count = 0;
  job.low_risk_count = 0;
  job.verifications_passed = 0;

  for (const auto& tx : job.accepted_transactions) {
    FeatureVector fv = AnalysisService::extractFeatures(tx);
    std::vector<uint64_t> feat_vec = fv.to_vector();

    // Call real LASC private inner product routine
    AnalysisResult res = lasc_->runPrivateInnerProduct(feat_vec, model_weights, num_parties, 35);

    BatchRecordResult rec;
    rec.transaction_id = tx.transaction_id;
    rec.features = feat_vec;
    rec.secure_result = res.secure_result;
    rec.expected_plaintext = res.expected_plaintext;
    rec.verified = res.verification.matches_plaintext;
    rec.risk_level = res.risk_level;

    if (rec.verified) {
      job.verifications_passed++;
    }
    if (rec.risk_level == "ELEVATED_RISK") {
      job.elevated_risk_count++;
    } else {
      job.low_risk_count++;
    }

    job.results.push_back(rec);
    job.records_processed++;
  }

  job.status = "completed";
  job.completed_at = std::chrono::duration_cast<std::chrono::seconds>(
      std::chrono::system_clock::now().time_since_epoch()).count();
  store_->updateBatchJob(job);

  return job;
}

std::optional<BatchJob> UploadService::getBatchJob(const std::string& job_id) {
  return store_->getBatchJob(job_id);
}

} // namespace lasc::demo

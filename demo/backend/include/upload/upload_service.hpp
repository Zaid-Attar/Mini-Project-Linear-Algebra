#ifndef LASC_DEMO_UPLOAD_UPLOAD_SERVICE_HPP_
#define LASC_DEMO_UPLOAD_UPLOAD_SERVICE_HPP_

#include <memory>
#include <string>
#include <vector>
#include <optional>
#include "storage/session_store.hpp"
#include "upload/validation_report.hpp"
#include "upload/batch_job.hpp"
#include "lasc_adapter/lasc_service.hpp"

namespace lasc::demo {

class UploadService {
 public:
  UploadService(
      std::shared_ptr<SessionStore> store,
      std::shared_ptr<LascService> lasc)
      : store_(std::move(store)), lasc_(std::move(lasc)) {}

  // Processes uploaded content (CSV or JSON)
  ValidationReport processUpload(
      const std::string& session_id,
      const std::string& participant_id,
      const std::string& file_content,
      const std::string& format_hint = "");

  // Confirms validated upload for batch processing
  std::optional<BatchJob> confirmBatchJob(
      const std::string& session_id,
      const std::string& upload_id,
      const std::vector<uint64_t>& weights = {2, 3, 5});

  // Get job status and results
  std::optional<BatchJob> getBatchJob(const std::string& job_id);

 private:
  std::shared_ptr<SessionStore> store_;
  std::shared_ptr<LascService> lasc_;
  std::string generateUploadId();
  std::string generateJobId();
};

} // namespace lasc::demo

#endif // LASC_DEMO_UPLOAD_UPLOAD_SERVICE_HPP_

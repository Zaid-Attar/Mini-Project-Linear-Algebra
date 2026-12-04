#ifndef LASC_DEMO_STORAGE_SESSION_STORE_HPP_
#define LASC_DEMO_STORAGE_SESSION_STORE_HPP_

#include <string>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include "domain/session.hpp"
#include "upload/validation_report.hpp"
#include "upload/batch_job.hpp"

namespace lasc::demo {

class SessionStore {
 public:
  SessionStore() = default;

  // Session management
  bool saveSession(const Session& session);
  std::optional<Session> getSession(const std::string& session_id);
  std::optional<Session> findSessionByCode(const std::string& join_code);
  std::vector<Session> getAllSessions();
  bool updateSession(const Session& session);
  bool deleteSession(const std::string& session_id);

  // Participant authentication/verification
  std::optional<Participant> getParticipant(
      const std::string& session_id, const std::string& participant_id);
  bool updateParticipant(
      const std::string& session_id, const Participant& participant);
  bool validateParticipantToken(
      const std::string& session_id,
      const std::string& participant_id,
      const std::string& token);

  // Upload reports
  bool saveUploadReport(const ValidationReport& report);
  std::optional<ValidationReport> getUploadReport(const std::string& upload_id);

  // Batch jobs
  bool saveBatchJob(const BatchJob& job);
  std::optional<BatchJob> getBatchJob(const std::string& job_id);
  std::optional<BatchJob> getBatchJobByUploadId(const std::string& upload_id);
  bool updateBatchJob(const BatchJob& job);

 private:
  std::mutex mutex_;
  std::map<std::string, Session> sessions_;
  std::map<std::string, std::string> code_to_session_id_;
  std::map<std::string, ValidationReport> upload_reports_;
  std::map<std::string, BatchJob> batch_jobs_;
  std::map<std::string, std::string> upload_id_to_job_id_;
};

} // namespace lasc::demo

#endif // LASC_DEMO_STORAGE_SESSION_STORE_HPP_

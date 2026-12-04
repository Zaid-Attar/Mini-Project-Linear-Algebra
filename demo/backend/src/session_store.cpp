#include "storage/session_store.hpp"

namespace lasc::demo {

bool SessionStore::saveSession(const Session& session) {
  std::lock_guard<std::mutex> lock(mutex_);
  sessions_[session.session_id] = session;
  code_to_session_id_[session.join_code] = session.session_id;
  return true;
}

std::optional<Session> SessionStore::getSession(const std::string& session_id) {
  std::lock_guard<std::mutex> lock(mutex_);
  auto it = sessions_.find(session_id);
  if (it != sessions_.end()) {
    return it->second;
  }
  return std::nullopt;
}

std::optional<Session> SessionStore::findSessionByCode(const std::string& join_code) {
  std::lock_guard<std::mutex> lock(mutex_);
  auto it = code_to_session_id_.find(join_code);
  if (it != code_to_session_id_.end()) {
    auto sit = sessions_.find(it->second);
    if (sit != sessions_.end()) {
      return sit->second;
    }
  }
  return std::nullopt;
}

std::vector<Session> SessionStore::getAllSessions() {
  std::lock_guard<std::mutex> lock(mutex_);
  std::vector<Session> result;
  result.reserve(sessions_.size());
  for (const auto& [_, sess] : sessions_) {
    result.push_back(sess);
  }
  return result;
}

bool SessionStore::updateSession(const Session& session) {
  std::lock_guard<std::mutex> lock(mutex_);
  auto it = sessions_.find(session.session_id);
  if (it == sessions_.end()) {
    return false;
  }
  it->second = session;
  code_to_session_id_[session.join_code] = session.session_id;
  return true;
}

bool SessionStore::deleteSession(const std::string& session_id) {
  std::lock_guard<std::mutex> lock(mutex_);
  auto it = sessions_.find(session_id);
  if (it != sessions_.end()) {
    code_to_session_id_.erase(it->second.join_code);
    sessions_.erase(it);
    return true;
  }
  return false;
}

std::optional<Participant> SessionStore::getParticipant(
    const std::string& session_id, const std::string& participant_id) {
  std::lock_guard<std::mutex> lock(mutex_);
  auto it = sessions_.find(session_id);
  if (it == sessions_.end()) return std::nullopt;
  auto pit = it->second.participants.find(participant_id);
  if (pit == it->second.participants.end()) return std::nullopt;
  return pit->second;
}

bool SessionStore::updateParticipant(
    const std::string& session_id, const Participant& participant) {
  std::lock_guard<std::mutex> lock(mutex_);
  auto it = sessions_.find(session_id);
  if (it == sessions_.end()) return false;
  it->second.participants[participant.participant_id] = participant;
  return true;
}

bool SessionStore::validateParticipantToken(
    const std::string& session_id,
    const std::string& participant_id,
    const std::string& token) {
  std::lock_guard<std::mutex> lock(mutex_);
  auto it = sessions_.find(session_id);
  if (it == sessions_.end()) return false;
  auto pit = it->second.participants.find(participant_id);
  if (pit == it->second.participants.end()) return false;
  return pit->second.participant_token == token;
}

bool SessionStore::saveUploadReport(const ValidationReport& report) {
  std::lock_guard<std::mutex> lock(mutex_);
  upload_reports_[report.upload_id] = report;
  return true;
}

std::optional<ValidationReport> SessionStore::getUploadReport(const std::string& upload_id) {
  std::lock_guard<std::mutex> lock(mutex_);
  auto it = upload_reports_.find(upload_id);
  if (it != upload_reports_.end()) {
    return it->second;
  }
  return std::nullopt;
}

bool SessionStore::saveBatchJob(const BatchJob& job) {
  std::lock_guard<std::mutex> lock(mutex_);
  batch_jobs_[job.job_id] = job;
  if (!job.upload_id.empty()) {
    upload_id_to_job_id_[job.upload_id] = job.job_id;
  }
  return true;
}

std::optional<BatchJob> SessionStore::getBatchJob(const std::string& job_id) {
  std::lock_guard<std::mutex> lock(mutex_);
  auto it = batch_jobs_.find(job_id);
  if (it != batch_jobs_.end()) {
    return it->second;
  }
  return std::nullopt;
}

std::optional<BatchJob> SessionStore::getBatchJobByUploadId(const std::string& upload_id) {
  std::lock_guard<std::mutex> lock(mutex_);
  auto it = upload_id_to_job_id_.find(upload_id);
  if (it != upload_id_to_job_id_.end()) {
    auto jit = batch_jobs_.find(it->second);
    if (jit != batch_jobs_.end()) {
      return jit->second;
    }
  }
  return std::nullopt;
}

bool SessionStore::updateBatchJob(const BatchJob& job) {
  std::lock_guard<std::mutex> lock(mutex_);
  auto it = batch_jobs_.find(job.job_id);
  if (it == batch_jobs_.end()) return false;
  it->second = job;
  return true;
}

} // namespace lasc::demo

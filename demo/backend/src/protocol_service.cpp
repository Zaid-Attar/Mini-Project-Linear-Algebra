#include "application/protocol_service.hpp"

namespace lasc::demo {

ComputeResponse ProtocolService::runComputation(const std::string& session_id) {
  ComputeResponse resp;
  auto session_opt = store_->getSession(session_id);
  if (!session_opt) {
    resp.success = false;
    resp.message = "Session not found";
    return resp;
  }

  Session session = *session_opt;
  if (session.status == SessionStatus::CLOSED) {
    resp.success = false;
    resp.message = "Session is closed";
    return resp;
  }

  if (session.participants.size() < session.participant_count) {
    resp.success = false;
    resp.message = "Participant count not met. Required: " +
                   std::to_string(session.participant_count) +
                   ", Joined: " + std::to_string(session.participants.size());
    return resp;
  }

  // Find Bank A input and Bank B input
  std::vector<uint64_t> vec_a;
  std::vector<uint64_t> vec_b;

  auto it_a = session.participants.find("A");
  if (it_a != session.participants.end() && it_a->second.has_input) {
    vec_a = it_a->second.private_vector;
  }

  auto it_b = session.participants.find("B");
  if (it_b != session.participants.end() && it_b->second.has_input) {
    vec_b = it_b->second.private_vector;
  } else {
    // If Bank B has not submitted custom weights, use the standard illustrative weights [2, 3, 5]
    vec_b = {2, 3, 5};
  }

  if (vec_a.empty()) {
    resp.success = false;
    resp.message = "Participant A has not submitted transaction or feature inputs yet";
    return resp;
  }

  if (vec_a.size() != vec_b.size()) {
    resp.success = false;
    resp.message = "Dimension mismatch: Bank A vector has length " +
                   std::to_string(vec_a.size()) +
                   ", Bank B vector has length " + std::to_string(vec_b.size());
    return resp;
  }

  // Transition to COMPUTING
  session.status = SessionStatus::COMPUTING;
  store_->updateSession(session);

  AnalysisResult result;
  if (session.computation == "secure_addition") {
    result = lasc_->runSecureAddition(vec_a, vec_b, session.participant_count);
  } else {
    result = lasc_->runPrivateInnerProduct(vec_a, vec_b, session.participant_count, 35);
  }

  // Transition to COMPLETED
  session.status = SessionStatus::COMPLETED;
  session.result = result;
  store_->updateSession(session);

  resp.success = true;
  resp.job_id = "job_single_" + session.session_id;
  resp.status = "completed";
  resp.message = "Secure multi-party computation completed successfully";
  resp.result = result;
  return resp;
}

std::optional<AnalysisResult> ProtocolService::getResult(const std::string& session_id) {
  auto session_opt = store_->getSession(session_id);
  if (!session_opt || !session_opt->result) {
    return std::nullopt;
  }
  return session_opt->result;
}

} // namespace lasc::demo

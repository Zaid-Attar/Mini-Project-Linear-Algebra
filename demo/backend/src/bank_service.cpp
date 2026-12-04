#include "application/bank_service.hpp"
#include "application/analysis_service.hpp"

namespace lasc::demo {

SubmitInputResponse BankService::submitTransaction(
    const std::string& session_id,
    const std::string& participant_id,
    const RawTransaction& tx) {
  SubmitInputResponse resp;
  auto session_opt = store_->getSession(session_id);
  if (!session_opt) {
    resp.accepted = false;
    resp.message = "Session not found";
    return resp;
  }
  if (session_opt->status == SessionStatus::CLOSED) {
    resp.accepted = false;
    resp.message = "Session is closed";
    return resp;
  }

  auto p_opt = store_->getParticipant(session_id, participant_id);
  if (!p_opt) {
    resp.accepted = false;
    resp.message = "Participant not found in session";
    return resp;
  }

  std::string val_err;
  if (!AnalysisService::validateTransaction(tx, val_err)) {
    resp.accepted = false;
    resp.message = val_err;
    return resp;
  }

  FeatureVector fv = AnalysisService::extractFeatures(tx);
  std::vector<uint64_t> vec = fv.to_vector();

  Participant p = *p_opt;
  p.has_input = true;
  p.raw_tx = tx;
  p.private_vector = vec;
  p.status = ParticipantStatus::INPUT_SUBMITTED;
  store_->updateParticipant(session_id, p);

  // Update session status if ready
  auto updated_sess = store_->getSession(session_id);
  if (updated_sess && updated_sess->can_start()) {
    updated_sess->status = SessionStatus::READY_TO_COMPUTE;
    store_->updateSession(*updated_sess);
  }

  resp.accepted = true;
  resp.features = vec;
  resp.status = "input_submitted";
  resp.message = "Features extracted and securely registered";
  return resp;
}

SubmitInputResponse BankService::submitPrivateVector(
    const std::string& session_id,
    const std::string& participant_id,
    const std::vector<uint64_t>& vector) {
  SubmitInputResponse resp;
  auto session_opt = store_->getSession(session_id);
  if (!session_opt) {
    resp.accepted = false;
    resp.message = "Session not found";
    return resp;
  }
  if (session_opt->status == SessionStatus::CLOSED) {
    resp.accepted = false;
    resp.message = "Session is closed";
    return resp;
  }

  auto p_opt = store_->getParticipant(session_id, participant_id);
  if (!p_opt) {
    resp.accepted = false;
    resp.message = "Participant not found in session";
    return resp;
  }

  std::string val_err;
  if (!AnalysisService::validateVector(vector, 3, session_opt->field_modulus, val_err)) {
    resp.accepted = false;
    resp.message = val_err;
    return resp;
  }

  Participant p = *p_opt;
  p.has_input = true;
  p.private_vector = vector;
  p.status = ParticipantStatus::INPUT_SUBMITTED;
  store_->updateParticipant(session_id, p);

  auto updated_sess = store_->getSession(session_id);
  if (updated_sess && updated_sess->can_start()) {
    updated_sess->status = SessionStatus::READY_TO_COMPUTE;
    store_->updateSession(*updated_sess);
  }

  resp.accepted = true;
  resp.features = vector;
  resp.status = "input_submitted";
  resp.message = "Private vector registered";
  return resp;
}

std::optional<Participant> BankService::getParticipant(
    const std::string& session_id,
    const std::string& participant_id) {
  return store_->getParticipant(session_id, participant_id);
}

} // namespace lasc::demo

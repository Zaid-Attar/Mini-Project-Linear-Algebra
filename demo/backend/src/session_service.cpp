#include "application/session_service.hpp"
#include <random>
#include <chrono>

namespace lasc::demo {

std::string SessionService::generateId(std::size_t length) {
  static const char charset[] = "0123456789abcdefghijklmnopqrstuvwxyz";
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<std::size_t> dis(0, sizeof(charset) - 2);
  std::string s;
  s.reserve(length);
  for (std::size_t i = 0; i < length; ++i) {
    s += charset[dis(gen)];
  }
  return s;
}

std::string SessionService::generateJoinCode(std::size_t length) {
  static const char charset[] = "23456789ABCDEFGHJKLMNPQRSTUVWXYZ"; // avoid ambiguous 0,O,1,I
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<std::size_t> dis(0, sizeof(charset) - 2);
  std::string s;
  s.reserve(length);
  for (std::size_t i = 0; i < length; ++i) {
    s += charset[dis(gen)];
  }
  return s;
}

std::string SessionService::generateToken(std::size_t length) {
  static const char charset[] = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<std::size_t> dis(0, sizeof(charset) - 2);
  std::string s;
  s.reserve(length);
  for (std::size_t i = 0; i < length; ++i) {
    s += charset[dis(gen)];
  }
  return s;
}

std::optional<CreateSessionResult> SessionService::createSession(
    const std::string& label,
    std::size_t participant_count,
    const std::string& computation,
    uint64_t field_modulus) {
  if (participant_count < 2) {
    participant_count = 2;
  }
  if (field_modulus == 0) {
    field_modulus = 97;
  }

  Session session;
  session.session_id = "sess_" + generateId(8);
  session.join_code = generateJoinCode(6);
  session.label = label.empty() ? "Cross-Bank Fraud Demo" : label;
  session.participant_count = participant_count;
  session.computation = computation.empty() ? "private_inner_product" : computation;
  session.field_modulus = field_modulus;
  session.status = SessionStatus::WAITING_FOR_PARTICIPANTS;
  session.created_at = std::chrono::duration_cast<std::chrono::seconds>(
      std::chrono::system_clock::now().time_since_epoch()).count();

  // Create default participant Bank A (the session creator)
  Participant bank_a;
  bank_a.participant_id = "A";
  bank_a.participant_token = generateToken(24);
  bank_a.label = "Bank A";
  bank_a.status = ParticipantStatus::JOINED;
  bank_a.joined_at = session.created_at;
  session.participants["A"] = bank_a;

  if (store_->saveSession(session)) {
    CreateSessionResult res;
    res.session_id = session.session_id;
    res.join_code = session.join_code;
    res.status = session_status_to_string(session.status);
    return res;
  }
  return std::nullopt;
}

std::optional<JoinSessionResult> SessionService::joinSession(
    const std::string& session_id,
    const std::string& join_code,
    const std::string& participant_label) {
  auto session_opt = store_->getSession(session_id);
  if (!session_opt) {
    // Try lookup by join_code if session_id is a join_code
    session_opt = store_->findSessionByCode(join_code);
  }
  if (!session_opt) {
    return std::nullopt;
  }

  Session session = *session_opt;
  if (session.status == SessionStatus::CLOSED) {
    return std::nullopt;
  }
  if (session.join_code != join_code) {
    return std::nullopt;
  }

  // Check if participant count already reached
  // If label matches an existing participant that has no token or reconnecting, handle it
  std::string assigned_id;
  for (const auto& [id, p] : session.participants) {
    if (p.label == participant_label) {
      assigned_id = id;
      break;
    }
  }

  if (assigned_id.empty()) {
    if (session.participants.size() >= session.participant_count) {
      return std::nullopt; // limit reached
    }
    // Determine next letter ID: B, C, D...
    char next_letter = 'B';
    while (session.participants.find(std::string(1, next_letter)) != session.participants.end()) {
      next_letter++;
    }
    assigned_id = std::string(1, next_letter);
  }

  Participant p;
  p.participant_id = assigned_id;
  p.participant_token = generateToken(24);
  p.label = participant_label.empty() ? ("Bank " + assigned_id) : participant_label;
  p.status = ParticipantStatus::JOINED;
  p.joined_at = std::chrono::duration_cast<std::chrono::seconds>(
      std::chrono::system_clock::now().time_since_epoch()).count();

  session.participants[assigned_id] = p;

  if (session.participants.size() >= session.participant_count) {
    session.status = SessionStatus::COLLECTING_INPUTS;
  }
  store_->updateSession(session);

  JoinSessionResult res;
  res.session_id = session.session_id;
  res.participant_id = p.participant_id;
  res.participant_token = p.participant_token;
  res.status = participant_status_to_string(p.status);
  res.label = p.label;
  return res;
}

std::optional<Session> SessionService::getSession(const std::string& session_id) {
  return store_->getSession(session_id);
}

std::vector<Session> SessionService::getAllSessions() {
  return store_->getAllSessions();
}

bool SessionService::closeSession(const std::string& session_id) {
  auto session_opt = store_->getSession(session_id);
  if (!session_opt) return false;
  Session session = *session_opt;
  session.status = SessionStatus::CLOSED;
  return store_->updateSession(session);
}

} // namespace lasc::demo

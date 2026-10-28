#ifndef LASC_DEMO_DOMAIN_SESSION_HPP_
#define LASC_DEMO_DOMAIN_SESSION_HPP_

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <optional>
#include "domain/participant.hpp"
#include "domain/analysis_result.hpp"

namespace lasc::demo {

enum class SessionStatus {
  CREATED,
  WAITING_FOR_PARTICIPANTS,
  COLLECTING_INPUTS,
  READY_TO_COMPUTE,
  COMPUTING,
  COMPLETED,
  CLOSED
};

inline std::string session_status_to_string(SessionStatus s) {
  switch (s) {
    case SessionStatus::CREATED: return "created";
    case SessionStatus::WAITING_FOR_PARTICIPANTS: return "waiting_for_participants";
    case SessionStatus::COLLECTING_INPUTS: return "collecting_inputs";
    case SessionStatus::READY_TO_COMPUTE: return "ready_to_compute";
    case SessionStatus::COMPUTING: return "computing";
    case SessionStatus::COMPLETED: return "completed";
    case SessionStatus::CLOSED: return "closed";
  }
  return "unknown";
}

struct Session {
  std::string session_id;
  std::string join_code;
  std::string label;
  std::size_t participant_count = 3;
  std::string computation = "private_inner_product";
  std::uint64_t field_modulus = 97;
  
  SessionStatus status = SessionStatus::WAITING_FOR_PARTICIPANTS;
  std::uint64_t created_at = 0;
  
  // Participants indexed by participant_id
  std::map<std::string, Participant> participants;
  
  // Execution result once completed
  std::optional<AnalysisResult> result;
  
  // Helper to check if can start computation
  bool can_start() const {
    if (status == SessionStatus::CLOSED || status == SessionStatus::COMPUTING) {
      return false;
    }
    if (participants.size() < participant_count) {
      return false;
    }
    // Check if at least participant A (transaction) and participant B (weights) have inputs
    // or all participants have inputs
    std::size_t input_count = 0;
    for (const auto& [_, p] : participants) {
      if (p.has_input) {
        input_count++;
      }
    }
    // Need at least 2 participants with private inputs for inner product
    return input_count >= 2;
  }
};

} // namespace lasc::demo

#endif // LASC_DEMO_DOMAIN_SESSION_HPP_

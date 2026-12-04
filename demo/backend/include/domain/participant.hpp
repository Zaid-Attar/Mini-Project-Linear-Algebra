#ifndef LASC_DEMO_DOMAIN_PARTICIPANT_HPP_
#define LASC_DEMO_DOMAIN_PARTICIPANT_HPP_

#include <cstdint>
#include <string>
#include <vector>
#include "domain/transaction.hpp"

namespace lasc::demo {

enum class ParticipantStatus {
  JOINED,
  INPUT_SUBMITTED
};

inline std::string participant_status_to_string(ParticipantStatus s) {
  switch (s) {
    case ParticipantStatus::JOINED: return "joined";
    case ParticipantStatus::INPUT_SUBMITTED: return "input_submitted";
  }
  return "unknown";
}

struct Participant {
  std::string participant_id;
  std::string participant_token;
  std::string label; // e.g. "Bank A", "Bank B", "Bank C"
  ParticipantStatus status = ParticipantStatus::JOINED;
  std::uint64_t joined_at = 0;

  // Private input owned by this participant (never exposed to other participants)
  bool has_input = false;
  std::vector<uint64_t> private_vector; // e.g. features for Bank A, weights for Bank B
  RawTransaction raw_tx; // Only stored locally for the submitting party
};

} // namespace lasc::demo

#endif // LASC_DEMO_DOMAIN_PARTICIPANT_HPP_

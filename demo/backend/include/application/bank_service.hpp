#ifndef LASC_DEMO_APPLICATION_BANK_SERVICE_HPP_
#define LASC_DEMO_APPLICATION_BANK_SERVICE_HPP_

#include <memory>
#include <string>
#include <vector>
#include <optional>
#include "domain/participant.hpp"
#include "domain/transaction.hpp"
#include "storage/session_store.hpp"

namespace lasc::demo {

struct SubmitInputResponse {
  bool accepted = false;
  std::vector<uint64_t> features;
  std::string status;
  std::string message;
};

class BankService {
 public:
  explicit BankService(std::shared_ptr<SessionStore> store)
      : store_(std::move(store)) {}

  SubmitInputResponse submitTransaction(
      const std::string& session_id,
      const std::string& participant_id,
      const RawTransaction& tx);

  SubmitInputResponse submitPrivateVector(
      const std::string& session_id,
      const std::string& participant_id,
      const std::vector<uint64_t>& vector);

  std::optional<Participant> getParticipant(
      const std::string& session_id,
      const std::string& participant_id);

 private:
  std::shared_ptr<SessionStore> store_;
};

} // namespace lasc::demo

#endif // LASC_DEMO_APPLICATION_BANK_SERVICE_HPP_

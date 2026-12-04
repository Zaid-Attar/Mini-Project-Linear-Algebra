#ifndef LASC_DEMO_APPLICATION_SESSION_SERVICE_HPP_
#define LASC_DEMO_APPLICATION_SESSION_SERVICE_HPP_

#include <memory>
#include <string>
#include <optional>
#include "domain/session.hpp"
#include "storage/session_store.hpp"

namespace lasc::demo {

struct CreateSessionResult {
  std::string session_id;
  std::string join_code;
  std::string status;
};

struct JoinSessionResult {
  std::string session_id;
  std::string participant_id;
  std::string participant_token;
  std::string status;
  std::string label;
};

class SessionService {
 public:
  explicit SessionService(std::shared_ptr<SessionStore> store)
      : store_(std::move(store)) {}

  std::optional<CreateSessionResult> createSession(
      const std::string& label,
      std::size_t participant_count,
      const std::string& computation,
      uint64_t field_modulus);

  std::optional<JoinSessionResult> joinSession(
      const std::string& session_id,
      const std::string& join_code,
      const std::string& participant_label);

  std::optional<Session> getSession(const std::string& session_id);
  std::vector<Session> getAllSessions();
  bool closeSession(const std::string& session_id);

 private:
  std::shared_ptr<SessionStore> store_;
  std::string generateId(std::size_t length = 8);
  std::string generateJoinCode(std::size_t length = 6);
  std::string generateToken(std::size_t length = 16);
};

} // namespace lasc::demo

#endif // LASC_DEMO_APPLICATION_SESSION_SERVICE_HPP_

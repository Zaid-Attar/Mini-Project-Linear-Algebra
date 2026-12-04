#ifndef LASC_DEMO_APPLICATION_PROTOCOL_SERVICE_HPP_
#define LASC_DEMO_APPLICATION_PROTOCOL_SERVICE_HPP_

#include <memory>
#include <string>
#include <optional>
#include "domain/analysis_result.hpp"
#include "storage/session_store.hpp"
#include "lasc_adapter/lasc_service.hpp"

namespace lasc::demo {

struct ComputeResponse {
  bool success = false;
  std::string job_id;
  std::string status;
  std::string message;
  std::optional<AnalysisResult> result;
};

class ProtocolService {
 public:
  ProtocolService(
      std::shared_ptr<SessionStore> store,
      std::shared_ptr<LascService> lasc)
      : store_(std::move(store)), lasc_(std::move(lasc)) {}

  ComputeResponse runComputation(const std::string& session_id);

  std::optional<AnalysisResult> getResult(const std::string& session_id);

 private:
  std::shared_ptr<SessionStore> store_;
  std::shared_ptr<LascService> lasc_;
};

} // namespace lasc::demo

#endif // LASC_DEMO_APPLICATION_PROTOCOL_SERVICE_HPP_

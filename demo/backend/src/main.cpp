#include <iostream>
#include <memory>
#include <string>
#include "../third_party/httplib.h"
#include "config/config.hpp"
#include "storage/session_store.hpp"
#include "application/session_service.hpp"
#include "application/bank_service.hpp"
#include "application/protocol_service.hpp"
#include "lasc_adapter/lasc_service.hpp"
#include "upload/upload_service.hpp"
#include "api/routes.hpp"

using namespace lasc::demo;

int main(int argc, char* argv[]) {
  ServerConfig config;

  // Simple CLI argument parsing
  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "--port" && i + 1 < argc) {
      config.port = std::stoi(argv[++i]);
    } else if (arg == "--host" && i + 1 < argc) {
      config.host = argv[++i];
    }
  }

  // Also check environment variable PORT
  const char* env_port = std::getenv("PORT");
  if (env_port != nullptr) {
    config.port = std::stoi(env_port);
  }

  std::cout << "====================================================================\n";
  std::cout << "  LASC DEMO BACKEND: Cross-Bank Fraud-Risk Analysis\n";
  std::cout << "  Linear Algebra Library for Secure Computation (C++17)\n";
  std::cout << "====================================================================\n";

  auto store = std::make_shared<SessionStore>();
  auto session_service = std::make_shared<SessionService>(store);
  auto bank_service = std::make_shared<BankService>(store);
  auto lasc_service = std::make_shared<LascService>(config.field_modulus);
  auto protocol_service = std::make_shared<ProtocolService>(store, lasc_service);
  auto upload_service = std::make_shared<UploadService>(store, lasc_service);

  httplib::Server svr;

  register_routes(
      svr,
      store,
      session_service,
      bank_service,
      protocol_service,
      upload_service,
      lasc_service);

  std::cout << "  Modulus: GF(" << config.field_modulus << ")\n";
  std::cout << "  Server listening on http://" << config.host << ":" << config.port << "\n";
  std::cout << "  Health check: http://localhost:" << config.port << "/api/v1/health\n";
  std::cout << "====================================================================\n";

  if (!svr.listen(config.host.c_str(), config.port)) {
    std::cerr << "Error: Failed to bind to " << config.host << ":" << config.port << "\n";
    return 1;
  }

  return 0;
}

#include <atomic>
#include <cctype>
#include <csignal>
#include <cstdlib>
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

namespace {

std::atomic<httplib::Server*> g_server_ptr{nullptr};

void handle_shutdown_signal(int signum) {
  httplib::Server* svr = g_server_ptr.load(std::memory_order_acquire);
  if (svr != nullptr) {
    svr->stop();
  }
  (void)signum;
}

bool parse_port_strict(const std::string& raw, int& out_port, std::string& out_error) {
  if (raw.empty()) {
    out_error = "PORT value is empty";
    return false;
  }
  for (unsigned char ch : raw) {
    if (!std::isdigit(ch)) {
      out_error = "PORT must be a positive integer between 1 and 65535";
      return false;
    }
  }
  try {
    std::size_t idx = 0;
    long parsed = std::stol(raw, &idx, 10);
    if (idx != raw.size() || parsed < 1 || parsed > 65535) {
      out_error = "PORT must be between 1 and 65535";
      return false;
    }
    out_port = static_cast<int>(parsed);
    return true;
  } catch (const std::exception&) {
    out_error = "PORT value is out of valid range";
    return false;
  }
}

} // namespace

int main(int argc, char* argv[]) {
  ServerConfig config;

  // Read PORT environment variable (Render supplies PORT at runtime)
  const char* env_port = std::getenv("PORT");
  if (env_port != nullptr && env_port[0] != '\0') {
    std::string port_err;
    if (!parse_port_strict(env_port, config.port, port_err)) {
      std::cerr << "Startup Error: Invalid PORT environment variable (" << port_err << ")\n";
      return 1;
    }
  }

  // Read optional ALLOWED_ORIGINS environment variable (comma-separated CORS allowlist)
  const char* env_origins = std::getenv("ALLOWED_ORIGINS");
  if (env_origins != nullptr && env_origins[0] != '\0') {
    config.allowed_origins = env_origins;
  }

  // Simple CLI argument parsing (overrides defaults/env when explicitly passed)
  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "--port") {
      if (i + 1 >= argc) {
        std::cerr << "Startup Error: --port requires a value\n";
        return 1;
      }
      std::string port_err;
      if (!parse_port_strict(argv[++i], config.port, port_err)) {
        std::cerr << "Startup Error: Invalid --port argument (" << port_err << ")\n";
        return 1;
      }
    } else if (arg == "--host") {
      if (i + 1 >= argc) {
        std::cerr << "Startup Error: --host requires a value\n";
        return 1;
      }
      config.host = argv[++i];
    }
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

  // Protect free-tier container memory & socket availability
  svr.set_payload_max_length(config.max_upload_bytes);
  svr.set_read_timeout(30, 0);
  svr.set_write_timeout(30, 0);

  register_routes(
      svr,
      store,
      session_service,
      bank_service,
      protocol_service,
      upload_service,
      lasc_service,
      config);

  g_server_ptr.store(&svr, std::memory_order_release);
  std::signal(SIGINT, handle_shutdown_signal);
  std::signal(SIGTERM, handle_shutdown_signal);

  std::cout << "  Bind address: " << config.host << ":" << config.port << "\n";
  std::cout << "  Max payload:  " << (config.max_upload_bytes / (1024 * 1024)) << " MB\n";
  std::cout << "  CORS policy:  "
            << (config.allowed_origins.empty() ? "local development origins only" : "configured ALLOWED_ORIGINS allowlist")
            << "\n";
  std::cout << "  Health paths: /health and /api/v1/health\n";
  std::cout << "====================================================================\n";

  if (!svr.listen(config.host.c_str(), config.port)) {
    g_server_ptr.store(nullptr, std::memory_order_release);
    std::cerr << "Startup Error: Failed to bind or listen on " << config.host << ":" << config.port << "\n";
    return 1;
  }

  g_server_ptr.store(nullptr, std::memory_order_release);
  std::cout << "Server shut down cleanly.\n";
  return 0;
}

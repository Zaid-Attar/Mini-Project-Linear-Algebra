#ifndef LASC_DEMO_CONFIG_HPP_
#define LASC_DEMO_CONFIG_HPP_

#include <cstdint>
#include <string>
#include <vector>

namespace lasc::demo {

struct ServerConfig {
  std::string host = "0.0.0.0";
  int port = 8080;
  std::string allowed_origins; // Comma-separated CORS origins from ALLOWED_ORIGINS
  
  // SMPC parameters
  static constexpr std::uint64_t DEFAULT_FIELD_MODULUS = 97;
  std::uint64_t field_modulus = DEFAULT_FIELD_MODULUS;
  
  // Demo defaults
  int default_threshold = 35;
  std::vector<std::uint64_t> default_weights = {2, 3, 5};
  
  // Resource limits (sized safely for free-tier containers)
  std::size_t max_upload_bytes = 10 * 1024 * 1024; // 10 MB
  std::size_t max_batch_records = 10000;
  std::size_t batch_chunk_size = 50;
  std::size_t min_participants = 2;
  std::size_t max_participants = 10;
  
  // Session timeouts (in seconds)
  std::uint64_t session_timeout_seconds = 7200; // 2 hours
};

} // namespace lasc::demo

#endif // LASC_DEMO_CONFIG_HPP_

#ifndef LASC_DEMO_API_REQUEST_TYPES_HPP_
#define LASC_DEMO_API_REQUEST_TYPES_HPP_

#include <string>
#include <vector>
#include <optional>
#include "domain/transaction.hpp"

namespace lasc::demo {

struct CreateSessionRequest {
  std::string label = "Cross-bank demo";
  std::size_t participant_count = 3;
  std::string computation = "private_inner_product";
  uint64_t field_modulus = 97;
};

struct JoinSessionRequest {
  std::string join_code;
  std::string participant_label;
};

struct SubmitInputRequest {
  std::optional<RawTransaction> transaction;
  std::optional<std::vector<uint64_t>> vector;
};

struct ComputeRequest {
  std::string computation = "private_inner_product";
};

} // namespace lasc::demo

#endif // LASC_DEMO_API_REQUEST_TYPES_HPP_

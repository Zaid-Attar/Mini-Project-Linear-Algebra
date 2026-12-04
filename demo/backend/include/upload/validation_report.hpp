#ifndef LASC_DEMO_UPLOAD_VALIDATION_REPORT_HPP_
#define LASC_DEMO_UPLOAD_VALIDATION_REPORT_HPP_

#include <cstdint>
#include <string>
#include <vector>

namespace lasc::demo {

struct ValidationError {
  std::size_t record = 0; // row number (1-indexed)
  std::string field;
  std::string message;
};

struct ValidationReport {
  std::string upload_id;
  std::string status = "validated"; // "validating", "validated", "rejected"
  std::string format;               // "csv" or "json"
  std::size_t records_received = 0;
  std::size_t records_accepted = 0;
  std::size_t records_rejected = 0;
  std::vector<ValidationError> errors;
};

} // namespace lasc::demo

#endif // LASC_DEMO_UPLOAD_VALIDATION_REPORT_HPP_

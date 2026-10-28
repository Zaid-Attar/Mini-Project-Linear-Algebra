#ifndef LASC_DEMO_UPLOAD_JSON_PARSER_HPP_
#define LASC_DEMO_UPLOAD_JSON_PARSER_HPP_

#include <string>
#include <vector>
#include "domain/transaction.hpp"
#include "upload/validation_report.hpp"

namespace lasc::demo {

class JsonParser {
 public:
  static ValidationReport parse(
      const std::string& json_content,
      std::vector<RawTransaction>& out_accepted,
      std::size_t max_records = 10000);
};

} // namespace lasc::demo

#endif // LASC_DEMO_UPLOAD_JSON_PARSER_HPP_

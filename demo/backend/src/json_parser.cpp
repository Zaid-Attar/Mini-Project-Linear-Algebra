#include "upload/json_parser.hpp"
#include "../third_party/json.hpp"

namespace lasc::demo {

using json = nlohmann::json;

ValidationReport JsonParser::parse(
    const std::string& json_content,
    std::vector<RawTransaction>& out_accepted,
    std::size_t max_records) {
  ValidationReport report;
  report.format = "json";

  json parsed;
  try {
    parsed = json::parse(json_content);
  } catch (const std::exception& e) {
    report.status = "rejected";
    report.errors.push_back({0, "syntax", std::string("Malformed JSON: ") + e.what()});
    return report;
  }

  json tx_array;
  if (parsed.is_array()) {
    tx_array = parsed;
  } else if (parsed.is_object() && parsed.contains("transactions") && parsed["transactions"].is_array()) {
    tx_array = parsed["transactions"];
  } else {
    report.status = "rejected";
    report.errors.push_back({0, "root", "JSON must be an array of objects or an object with 'transactions' array"});
    return report;
  }

  std::size_t record_num = 0;
  for (const auto& item : tx_array) {
    record_num++;
    report.records_received++;

    if (report.records_received > max_records) {
      report.errors.push_back(
          {record_num, "limit", "Exceeded maximum allowed record limit of " + std::to_string(max_records)});
      report.records_rejected++;
      continue;
    }

    if (!item.is_object()) {
      report.errors.push_back({record_num, "record", "Record must be a JSON object"});
      report.records_rejected++;
      continue;
    }

    RawTransaction tx;
    tx.transaction_id = item.value("transaction_id", "TX-" + std::to_string(record_num));
    bool valid = true;

    // Check amount
    if (!item.contains("amount") || !item["amount"].is_number()) {
      report.errors.push_back({record_num, "amount", "missing or non-numeric amount"});
      valid = false;
    } else {
      tx.amount = item["amount"].get<double>();
      if (tx.amount < 0.0) {
        report.errors.push_back({record_num, "amount", "must be non-negative"});
        valid = false;
      }
    }

    // Check usual_amount
    if (!item.contains("usual_amount") || !item["usual_amount"].is_number()) {
      report.errors.push_back({record_num, "usual_amount", "missing or non-numeric usual_amount"});
      valid = false;
    } else {
      tx.usual_amount = item["usual_amount"].get<double>();
      if (tx.usual_amount <= 0.0) {
        report.errors.push_back({record_num, "usual_amount", "must be strictly greater than zero"});
        valid = false;
      }
    }

    // Check transactions_last_hour
    if (!item.contains("transactions_last_hour") || !item["transactions_last_hour"].is_number_integer()) {
      report.errors.push_back({record_num, "transactions_last_hour", "missing or non-integer transactions_last_hour"});
      valid = false;
    } else {
      tx.transactions_last_hour = item["transactions_last_hour"].get<int64_t>();
      if (tx.transactions_last_hour < 0) {
        report.errors.push_back({record_num, "transactions_last_hour", "must be non-negative"});
        valid = false;
      }
    }

    // Check new_recipient
    if (!item.contains("new_recipient")) {
      report.errors.push_back({record_num, "new_recipient", "missing field"});
      valid = false;
    } else {
      if (item["new_recipient"].is_boolean()) {
        tx.new_recipient = item["new_recipient"].get<bool>();
      } else if (item["new_recipient"].is_number_integer()) {
        tx.new_recipient = (item["new_recipient"].get<int>() != 0);
      } else {
        report.errors.push_back({record_num, "new_recipient", "must be boolean"});
        valid = false;
      }
    }

    if (valid) {
      report.records_accepted++;
      out_accepted.push_back(tx);
    } else {
      report.records_rejected++;
    }
  }

  report.status = (report.records_rejected == 0) ? "validated" : "completed_with_errors";
  return report;
}

} // namespace lasc::demo

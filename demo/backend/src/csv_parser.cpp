#include "upload/csv_parser.hpp"
#include <sstream>
#include <algorithm>
#include <cctype>

namespace lasc::demo {

namespace {

std::string trim(const std::string& str) {
  auto start = str.find_first_not_of(" \t\r\n\"");
  if (start == std::string::npos) return "";
  auto end = str.find_last_not_of(" \t\r\n\"");
  return str.substr(start, end - start + 1);
}

std::vector<std::string> split_csv_line(const std::string& line) {
  std::vector<std::string> tokens;
  std::string current;
  bool in_quotes = false;
  for (char ch : line) {
    if (ch == '\"') {
      in_quotes = !in_quotes;
    } else if (ch == ',' && !in_quotes) {
      tokens.push_back(trim(current));
      current.clear();
    } else {
      current += ch;
    }
  }
  tokens.push_back(trim(current));
  return tokens;
}

bool parse_boolean(const std::string& val, bool& out_val) {
  std::string lower = val;
  std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
  if (lower == "true" || lower == "1" || lower == "yes" || lower == "y") {
    out_val = true;
    return true;
  }
  if (lower == "false" || lower == "0" || lower == "no" || lower == "n") {
    out_val = false;
    return true;
  }
  return false;
}

} // namespace

ValidationReport CsvParser::parse(
    const std::string& csv_content,
    std::vector<RawTransaction>& out_accepted,
    std::size_t max_records) {
  ValidationReport report;
  report.format = "csv";

  std::istringstream stream(csv_content);
  std::string line;
  
  if (!std::getline(stream, line)) {
    report.status = "rejected";
    report.errors.push_back({0, "file", "CSV file is empty"});
    return report;
  }

  // Header parsing
  auto headers = split_csv_line(line);
  int idx_id = -1, idx_amount = -1, idx_usual = -1, idx_freq = -1, idx_recip = -1;
  for (std::size_t i = 0; i < headers.size(); ++i) {
    std::string h = headers[i];
    std::transform(h.begin(), h.end(), h.begin(), ::tolower);
    if (h == "transaction_id" || h == "tx_id" || h == "id") idx_id = i;
    else if (h == "amount") idx_amount = i;
    else if (h == "usual_amount" || h == "usual") idx_usual = i;
    else if (h == "transactions_last_hour" || h == "freq" || h == "frequency") idx_freq = i;
    else if (h == "new_recipient" || h == "new_recip") idx_recip = i;
  }

  if (idx_amount == -1 || idx_usual == -1 || idx_freq == -1 || idx_recip == -1) {
    report.status = "rejected";
    report.errors.push_back(
        {1, "header", "Required CSV columns missing: amount, usual_amount, transactions_last_hour, new_recipient"});
    return report;
  }

  std::size_t record_num = 0;
  while (std::getline(stream, line)) {
    if (line.empty() || line.find_first_not_of(" \t\r\n") == std::string::npos) {
      continue; // skip blank lines
    }
    record_num++;
    report.records_received++;

    if (report.records_received > max_records) {
      report.errors.push_back(
          {record_num, "limit", "Exceeded maximum allowed record limit of " + std::to_string(max_records)});
      report.records_rejected++;
      continue;
    }

    auto cols = split_csv_line(line);
    if (cols.size() < headers.size()) {
      report.errors.push_back({record_num, "row", "Incomplete row: unexpected column count"});
      report.records_rejected++;
      continue;
    }

    RawTransaction tx;
    tx.transaction_id = (idx_id >= 0 && idx_id < (int)cols.size())
                            ? cols[idx_id]
                            : ("TX-" + std::to_string(record_num));

    bool valid = true;
    try {
      tx.amount = std::stod(cols[idx_amount]);
      if (tx.amount < 0.0) {
        report.errors.push_back({record_num, "amount", "must be non-negative"});
        valid = false;
      }
    } catch (...) {
      report.errors.push_back({record_num, "amount", "invalid numeric format"});
      valid = false;
    }

    try {
      tx.usual_amount = std::stod(cols[idx_usual]);
      if (tx.usual_amount <= 0.0) {
        report.errors.push_back({record_num, "usual_amount", "must be strictly greater than zero"});
        valid = false;
      }
    } catch (...) {
      report.errors.push_back({record_num, "usual_amount", "invalid numeric format"});
      valid = false;
    }

    try {
      tx.transactions_last_hour = std::stoll(cols[idx_freq]);
      if (tx.transactions_last_hour < 0) {
        report.errors.push_back({record_num, "transactions_last_hour", "must be non-negative"});
        valid = false;
      }
    } catch (...) {
      report.errors.push_back({record_num, "transactions_last_hour", "invalid integer format"});
      valid = false;
    }

    if (!parse_boolean(cols[idx_recip], tx.new_recipient)) {
      report.errors.push_back({record_num, "new_recipient", "must be boolean (true/false/1/0)"});
      valid = false;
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

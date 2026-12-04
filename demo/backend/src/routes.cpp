#include "api/routes.hpp"
#include "../third_party/json.hpp"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <sstream>
#include <vector>

namespace lasc::demo {

using json = nlohmann::json;

namespace {

std::string trim_copy(const std::string& s) {
  std::size_t start = 0;
  while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
    ++start;
  }
  std::size_t end = s.size();
  while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
    --end;
  }
  return s.substr(start, end - start);
}

std::string normalize_origin(const std::string& raw) {
  std::string out = trim_copy(raw);
  while (!out.empty() && out.back() == '/') {
    out.pop_back();
  }
  return out;
}

std::vector<std::string> parse_allowed_origins(const std::string& raw) {
  std::vector<std::string> origins;
  std::stringstream ss(raw);
  std::string token;
  while (std::getline(ss, token, ',')) {
    std::string normalized = normalize_origin(token);
    if (!normalized.empty()) {
      origins.push_back(normalized);
    }
  }
  return origins;
}

bool is_local_dev_origin(const std::string& origin) {
  static const char* kPrefixes[] = {
    "http://localhost",
    "https://localhost",
    "http://127.0.0.1",
    "https://127.0.0.1"
  };
  for (const char* prefix : kPrefixes) {
    std::string p(prefix);
    if (origin == p) {
      return true;
    }
    if (origin.size() > p.size() && origin.compare(0, p.size(), p) == 0 && origin[p.size()] == ':') {
      std::string port_part = origin.substr(p.size() + 1);
      if (!port_part.empty() &&
          std::all_of(port_part.begin(), port_part.end(), [](unsigned char ch) { return std::isdigit(ch); })) {
        return true;
      }
    }
  }
  return false;
}

bool contains_binary_bytes(const std::string& content) {
  return content.find('\0') != std::string::npos;
}

} // namespace

void register_routes(
    httplib::Server& svr,
    std::shared_ptr<SessionStore> store,
    std::shared_ptr<SessionService> session_service,
    std::shared_ptr<BankService> bank_service,
    std::shared_ptr<ProtocolService> protocol_service,
    std::shared_ptr<UploadService> upload_service,
    std::shared_ptr<LascService> lasc_service,
    const ServerConfig& config) {

  const std::vector<std::string> configured_origins = parse_allowed_origins(config.allowed_origins);
  const bool wildcard_origin = std::find(configured_origins.begin(), configured_origins.end(), "*") != configured_origins.end();

  auto apply_cors = [configured_origins, wildcard_origin](const httplib::Request& req, httplib::Response& res) {
    res.set_header("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
    res.set_header("Access-Control-Allow-Headers", "Content-Type, Authorization, X-Participant-Token");

    if (wildcard_origin) {
      res.set_header("Access-Control-Allow-Origin", "*");
      return;
    }

    if (!req.has_header("Origin")) {
      return;
    }

    std::string req_origin = normalize_origin(req.get_header_value("Origin"));
    bool allowed = false;
    if (configured_origins.empty()) {
      allowed = is_local_dev_origin(req_origin);
    } else {
      allowed = std::find(configured_origins.begin(), configured_origins.end(), req_origin) != configured_origins.end();
    }

    if (allowed) {
      res.set_header("Access-Control-Allow-Origin", req_origin);
      res.set_header("Vary", "Origin");
    }
  };

  auto set_cors_and_json = [apply_cors](const httplib::Request& req, httplib::Response& res, int status, const json& body) {
    res.status = status;
    apply_cors(req, res);
    res.set_header("Content-Type", "application/json");
    res.set_content(body.dump(), "application/json");
  };

  // Global error handler (e.g. 413 Payload Too Large from cpp-httplib)
  svr.set_error_handler([set_cors_and_json](const httplib::Request& req, httplib::Response& res) {
    if (!res.body.empty()) {
      return;
    }
    std::string msg = "Request could not be processed";
    if (res.status == 413) {
      msg = "Request payload exceeds maximum allowed size limit";
    } else if (res.status == 404) {
      msg = "Endpoint not found";
    } else if (res.status == 400) {
      msg = "Malformed request";
    } else if (res.status >= 500) {
      msg = "Internal server error";
    }
    set_cors_and_json(req, res, res.status, {{"error", msg}});
  });

  // Global CORS preflight handler
  svr.Options(R"(/.*)", [apply_cors](const httplib::Request& req, httplib::Response& res) {
    apply_cors(req, res);
    res.status = 204;
  });

  // 0a. Lightweight Root Health Check (Render Free health-check path)
  svr.Get("/health", [=](const httplib::Request& req, httplib::Response& res) {
    if (!lasc_service || !session_service) {
      set_cors_and_json(req, res, 503, {{"status", "unavailable"}, {"service", "LASC Backend"}});
      return;
    }
    json body = {
      {"status", "ok"},
      {"service", "LASC Backend"}
    };
    set_cors_and_json(req, res, 200, body);
  });

  // 0b. Detailed API Health Check
  svr.Get("/api/v1/health", [=](const httplib::Request& req, httplib::Response& res) {
    json body = {
      {"status", "ok"},
      {"service", "LASC Backend"},
      {"library", "Linear Algebra Library for Secure Computation (LASC) C++17"},
      {"default_modulus", 97},
      {"simulation_disclosure", "Centralized web demonstration layer for multi-party protocol simulation"}
    };
    set_cors_and_json(req, res, 200, body);
  });

  // 1. Create Session: POST /api/v1/sessions
  svr.Post("/api/v1/sessions", [=](const httplib::Request& req, httplib::Response& res) {
    try {
      json payload = json::parse(req.body.empty() ? "{}" : req.body);
      if (!payload.is_object()) {
        set_cors_and_json(req, res, 400, {{"error", "Request body must be a JSON object"}});
        return;
      }

      std::string label = payload.value("label", "Cross-Bank Fraud Demo");
      if (label.size() > 120) {
        set_cors_and_json(req, res, 400, {{"error", "Session label must not exceed 120 characters"}});
        return;
      }

      if (payload.contains("participant_count") && !payload["participant_count"].is_number_integer()) {
        set_cors_and_json(req, res, 400, {{"error", "participant_count must be an integer"}});
        return;
      }
      int64_t participant_count_raw = payload.value("participant_count", int64_t{3});
      if (participant_count_raw < static_cast<int64_t>(config.min_participants) ||
          participant_count_raw > static_cast<int64_t>(config.max_participants)) {
        set_cors_and_json(
            req,
            res,
            400,
            {{"error", "participant_count must be between " +
                       std::to_string(config.min_participants) + " and " +
                       std::to_string(config.max_participants)}});
        return;
      }
      std::size_t participant_count = static_cast<std::size_t>(participant_count_raw);

      std::string computation = payload.value("computation", "private_inner_product");
      if (computation != "private_inner_product" && computation != "secure_addition") {
        set_cors_and_json(req, res, 400, {{"error", "Unsupported computation type"}});
        return;
      }

      uint64_t field_modulus = config.field_modulus;
      if (payload.contains("field_modulus")) {
        if (!payload["field_modulus"].is_number_integer() || payload["field_modulus"].get<int64_t>() != 97) {
          set_cors_and_json(req, res, 400, {{"error", "Unsupported field_modulus value"}});
          return;
        }
        field_modulus = 97;
      }

      auto created = session_service->createSession(label, participant_count, computation, field_modulus);
      if (!created) {
        set_cors_and_json(req, res, 500, {{"error", "Failed to create session"}});
        return;
      }

      // Also get Bank A's token
      auto session = store->getSession(created->session_id);
      std::string bank_a_token;
      if (session && session->participants.count("A")) {
        bank_a_token = session->participants.at("A").participant_token;
      }

      json body = {
        {"session_id", created->session_id},
        {"join_code", created->join_code},
        {"status", created->status},
        {"participant_id", "A"},
        {"participant_token", bank_a_token},
        {"participant_label", "Bank A"}
      };
      set_cors_and_json(req, res, 201, body);
    } catch (const json::exception&) {
      set_cors_and_json(req, res, 400, {{"error", "Malformed JSON request payload"}});
    } catch (const std::exception&) {
      set_cors_and_json(req, res, 500, {{"error", "Unable to create session"}});
    }
  });

  // 2. Join Session: POST /api/v1/sessions/:session_id/join or POST /api/v1/sessions/join
  auto handle_join = [=](const std::string& session_id, const httplib::Request& req, httplib::Response& res) {
    try {
      json payload = json::parse(req.body);
      if (!payload.is_object()) {
        set_cors_and_json(req, res, 400, {{"error", "Request body must be a JSON object"}});
        return;
      }
      std::string join_code = payload.value("join_code", "");
      std::string label = payload.value("participant_label", "");

      if (join_code.empty()) {
        set_cors_and_json(req, res, 400, {{"error", "Missing join_code"}});
        return;
      }
      if (label.size() > 80) {
        set_cors_and_json(req, res, 400, {{"error", "participant_label must not exceed 80 characters"}});
        return;
      }

      auto join_res = session_service->joinSession(session_id, join_code, label);
      if (!join_res) {
        set_cors_and_json(req, res, 404, {{"error", "Invalid session, wrong join code, or session is full/closed"}});
        return;
      }

      json body = {
        {"session_id", join_res->session_id},
        {"participant_id", join_res->participant_id},
        {"participant_token", join_res->participant_token},
        {"participant_label", join_res->label},
        {"status", join_res->status}
      };
      set_cors_and_json(req, res, 200, body);
    } catch (const json::exception&) {
      set_cors_and_json(req, res, 400, {{"error", "Malformed JSON request payload"}});
    } catch (const std::exception&) {
      set_cors_and_json(req, res, 500, {{"error", "Unable to join session"}});
    }
  };

  svr.Post(R"(/api/v1/sessions/([^/]+)/join)", [=](const httplib::Request& req, httplib::Response& res) {
    handle_join(req.matches[1], req, res);
  });

  svr.Post("/api/v1/sessions/join", [=](const httplib::Request& req, httplib::Response& res) {
    handle_join("", req, res);
  });

  // 2b. List Sessions & Dashboard Metrics: GET /api/v1/sessions
  svr.Get("/api/v1/sessions", [=](const httplib::Request& req, httplib::Response& res) {
    try {
      auto all_sessions = session_service->getAllSessions();

      std::size_t total_active = 0;
      std::size_t total_banks = 0;
      std::size_t awaiting_participants = 0;
      std::size_t ready_to_compute = 0;
      std::size_t completed = 0;
      std::size_t verifications_passed = 0;

      json sessions_arr = json::array();
      for (const auto& s : all_sessions) {
        if (s.status != SessionStatus::CLOSED) {
          total_active++;
          total_banks += s.participants.size();
        }
        if (s.status == SessionStatus::WAITING_FOR_PARTICIPANTS || s.status == SessionStatus::COLLECTING_INPUTS) {
          awaiting_participants++;
        } else if (s.status == SessionStatus::READY_TO_COMPUTE) {
          ready_to_compute++;
        } else if (s.status == SessionStatus::COMPLETED) {
          completed++;
          if (s.result && s.result->verification.matches_plaintext) {
            verifications_passed++;
          }
        }

        sessions_arr.push_back({
          {"session_id", s.session_id},
          {"label", s.label},
          {"join_code", s.join_code},
          {"status", session_status_to_string(s.status)},
          {"participant_count", s.participant_count},
          {"joined_count", s.participants.size()},
          {"can_start", s.can_start()},
          {"created_at", s.created_at},
          {"has_result", s.result.has_value()},
          {"verified", s.result ? s.result->verification.matches_plaintext : false}
        });
      }

      json body = {
        {"summary", {
          {"total_active_sessions", total_active},
          {"total_participating_banks", total_banks},
          {"sessions_awaiting_participants", awaiting_participants},
          {"sessions_ready_to_compute", ready_to_compute},
          {"completed_computations", completed},
          {"verifications_passed", verifications_passed}
        }},
        {"sessions", sessions_arr}
      };
      set_cors_and_json(req, res, 200, body);
    } catch (const std::exception&) {
      set_cors_and_json(req, res, 500, {{"error", "Unable to list sessions"}});
    }
  });

  // 3. Get Session Status: GET /api/v1/sessions/:session_id
  svr.Get(R"(/api/v1/sessions/([^/]+))", [=](const httplib::Request& req, httplib::Response& res) {
    try {
      std::string session_id = req.matches[1];
      auto session_opt = session_service->getSession(session_id);
      if (!session_opt) {
        set_cors_and_json(req, res, 404, {{"error", "Session not found"}});
        return;
      }

      const auto& s = *session_opt;
      json participants_arr = json::array();
      // Intentionally omit private input values to maintain privacy boundary
      for (const auto& [pid, p] : s.participants) {
        participants_arr.push_back({
          {"participant_id", p.participant_id},
          {"label", p.label},
          {"status", participant_status_to_string(p.status)},
          {"has_input", p.has_input}
        });
      }

      json body = {
        {"session_id", s.session_id},
        {"label", s.label},
        {"join_code", s.join_code},
        {"status", session_status_to_string(s.status)},
        {"participant_count", s.participant_count},
        {"computation", s.computation},
        {"field_modulus", s.field_modulus},
        {"participants", participants_arr},
        {"can_start", s.can_start()}
      };
      set_cors_and_json(req, res, 200, body);
    } catch (const std::exception&) {
      set_cors_and_json(req, res, 500, {{"error", "Unable to retrieve session"}});
    }
  });

  // 4. Submit Local Input: POST /api/v1/sessions/:session_id/participants/:participant_id/input
  svr.Post(R"(/api/v1/sessions/([^/]+)/participants/([^/]+)/input)", [=](const httplib::Request& req, httplib::Response& res) {
    std::string session_id = req.matches[1];
    std::string participant_id = req.matches[2];

    try {
      json payload = json::parse(req.body);
      if (!payload.is_object()) {
        set_cors_and_json(req, res, 400, {{"error", "Request body must be a JSON object"}});
        return;
      }

      // Option A: Raw transaction record
      if (payload.contains("transaction") && payload["transaction"].is_object()) {
        const auto& tx_json = payload["transaction"];
        if (!tx_json.contains("amount") || !tx_json["amount"].is_number() ||
            !tx_json.contains("usual_amount") || !tx_json["usual_amount"].is_number() ||
            !tx_json.contains("transactions_last_hour") || !tx_json["transactions_last_hour"].is_number_integer()) {
          set_cors_and_json(req, res, 400, {{"error", "Invalid or missing numeric transaction fields"}});
          return;
        }

        RawTransaction tx;
        tx.transaction_id = tx_json.value("transaction_id", "TX-LOCAL");
        tx.amount = tx_json["amount"].get<double>();
        tx.usual_amount = tx_json["usual_amount"].get<double>();
        tx.transactions_last_hour = tx_json["transactions_last_hour"].get<int64_t>();
        tx.new_recipient = tx_json.value("new_recipient", false);

        auto submit_res = bank_service->submitTransaction(session_id, participant_id, tx);
        if (!submit_res.accepted) {
          set_cors_and_json(req, res, 400, {{"error", submit_res.message}});
          return;
        }

        json body = {
          {"accepted", true},
          {"features", submit_res.features},
          {"status", submit_res.status},
          {"message", submit_res.message}
        };
        set_cors_and_json(req, res, 200, body);
        return;
      }

      // Option B: Private vector (e.g. weights for Bank B or pre-encoded vector)
      if (payload.contains("vector") && payload["vector"].is_array()) {
        std::vector<uint64_t> vec;
        for (const auto& el : payload["vector"]) {
          if (!el.is_number_integer()) {
            set_cors_and_json(req, res, 400, {{"error", "Vector elements must be non-negative integers"}});
            return;
          }
          int64_t v = el.get<int64_t>();
          if (v < 0) {
            set_cors_and_json(req, res, 400, {{"error", "Vector elements must be non-negative integers"}});
            return;
          }
          vec.push_back(static_cast<uint64_t>(v));
        }

        auto submit_res = bank_service->submitPrivateVector(session_id, participant_id, vec);
        if (!submit_res.accepted) {
          set_cors_and_json(req, res, 400, {{"error", submit_res.message}});
          return;
        }

        json body = {
          {"accepted", true},
          {"features", submit_res.features},
          {"status", submit_res.status},
          {"message", submit_res.message}
        };
        set_cors_and_json(req, res, 200, body);
        return;
      }

      set_cors_and_json(req, res, 400, {{"error", "Request must contain either 'transaction' or 'vector'"}});
    } catch (const json::exception&) {
      set_cors_and_json(req, res, 400, {{"error", "Malformed JSON input payload"}});
    } catch (const std::exception&) {
      set_cors_and_json(req, res, 500, {{"error", "Unable to register input"}});
    }
  });

  // 5. Start Secure Computation: POST /api/v1/sessions/:session_id/compute
  svr.Post(R"(/api/v1/sessions/([^/]+)/compute)", [=](const httplib::Request& req, httplib::Response& res) {
    try {
      std::string session_id = req.matches[1];
      auto compute_res = protocol_service->runComputation(session_id);

      if (!compute_res.success) {
        set_cors_and_json(req, res, 409, {{"error", compute_res.message}});
        return;
      }

      json body = {
        {"job_id", compute_res.job_id},
        {"status", compute_res.status},
        {"message", compute_res.message}
      };
      if (compute_res.result) {
        const auto& r = *compute_res.result;
        body["result"] = {
          {"secure_result", r.secure_result},
          {"expected_plaintext", r.expected_plaintext},
          {"threshold", r.threshold},
          {"risk_level", r.risk_level},
          {"verification", {
            {"performed", r.verification.performed},
            {"matches_plaintext", r.verification.matches_plaintext},
            {"details", r.verification.details}
          }},
          {"execution_time_us", r.execution_time_us},
          {"parties_count", r.parties_count},
          {"vector_dimension", r.vector_dimension}
        };
      }
      set_cors_and_json(req, res, 200, body);
    } catch (const std::exception&) {
      set_cors_and_json(req, res, 500, {{"error", "Computation execution failed"}});
    }
  });

  // 6. Get Result: GET /api/v1/sessions/:session_id/result
  svr.Get(R"(/api/v1/sessions/([^/]+)/result)", [=](const httplib::Request& req, httplib::Response& res) {
    try {
      std::string session_id = req.matches[1];
      auto res_opt = protocol_service->getResult(session_id);
      if (!res_opt) {
        set_cors_and_json(req, res, 404, {{"error", "Result not yet available or computation not run"}});
        return;
      }

      const auto& r = *res_opt;
      json body = {
        {"status", "completed"},
        {"computation_type", r.computation_type},
        {"field_modulus", r.field_modulus},
        {"result", r.secure_result},
        {"expected_plaintext", r.expected_plaintext},
        {"threshold", r.threshold},
        {"risk_level", r.risk_level},
        {"disclaimer", r.disclaimer},
        {"verification", {
          {"performed", r.verification.performed},
          {"matches_plaintext", r.verification.matches_plaintext},
          {"details", r.verification.details}
        }},
        {"execution_time_us", r.execution_time_us},
        {"parties_count", r.parties_count},
        {"vector_dimension", r.vector_dimension}
      };
      set_cors_and_json(req, res, 200, body);
    } catch (const std::exception&) {
      set_cors_and_json(req, res, 500, {{"error", "Unable to retrieve computation result"}});
    }
  });

  // 7. Close Session: POST /api/v1/sessions/:session_id/close
  svr.Post(R"(/api/v1/sessions/([^/]+)/close)", [=](const httplib::Request& req, httplib::Response& res) {
    try {
      std::string session_id = req.matches[1];
      if (session_service->closeSession(session_id)) {
        set_cors_and_json(req, res, 200, {{"status", "closed"}});
      } else {
        set_cors_and_json(req, res, 404, {{"error", "Session not found"}});
      }
    } catch (const std::exception&) {
      set_cors_and_json(req, res, 500, {{"error", "Unable to close session"}});
    }
  });

  // 8. File Uploads (CSV/JSON): POST /api/v1/sessions/:session_id/participants/:participant_id/uploads
  svr.Post(R"(/api/v1/sessions/([^/]+)/participants/([^/]+)/uploads)", [=](const httplib::Request& req, httplib::Response& res) {
    try {
      std::string session_id = req.matches[1];
      std::string participant_id = req.matches[2];

      std::string file_content;
      std::string format_hint;

      // Check if multipart form
      if (req.is_multipart_form_data()) {
        if (req.has_file("file")) {
          auto file = req.get_file_value("file");
          file_content = std::move(file.content);
          std::string filename = file.filename;
          std::transform(filename.begin(), filename.end(), filename.begin(), ::tolower);
          if (filename.size() >= 5 && filename.substr(filename.size() - 5) == ".json") {
            format_hint = "json";
          } else if (filename.size() >= 4 && filename.substr(filename.size() - 4) == ".csv") {
            format_hint = "csv";
          }
        }
      } else {
        // Raw body upload
        file_content = req.body;
        if (req.has_header("Content-Type")) {
          std::string ct = req.get_header_value("Content-Type");
          if (ct.find("json") != std::string::npos) format_hint = "json";
          else if (ct.find("csv") != std::string::npos) format_hint = "csv";
        }
      }

      if (file_content.empty()) {
        set_cors_and_json(req, res, 400, {{"error", "Empty upload file"}});
        return;
      }

      if (file_content.size() > config.max_upload_bytes) {
        set_cors_and_json(req, res, 413, {{"error", "Uploaded file exceeds maximum allowed size limit (10 MB)"}});
        return;
      }

      if (contains_binary_bytes(file_content)) {
        set_cors_and_json(req, res, 400, {{"error", "Invalid file content: only UTF-8 CSV or JSON text files are supported"}});
        return;
      }

      // Verify content matches hinted format (do not rely solely on filename/MIME)
      auto first_char = file_content.find_first_not_of(" \t\r\n");
      if (first_char == std::string::npos) {
        set_cors_and_json(req, res, 400, {{"error", "Upload file contains only whitespace"}});
        return;
      }
      bool looks_like_json = (file_content[first_char] == '{' || file_content[first_char] == '[');
      if (format_hint == "json" && !looks_like_json) {
        set_cors_and_json(req, res, 400, {{"error", "File content is not valid JSON"}});
        return;
      }

      ValidationReport report = upload_service->processUpload(session_id, participant_id, file_content, format_hint);

      json errs_arr = json::array();
      for (const auto& err : report.errors) {
        errs_arr.push_back({
          {"record", err.record},
          {"field", err.field},
          {"message", err.message}
        });
      }

      json body = {
        {"upload_id", report.upload_id},
        {"status", report.status},
        {"format", report.format},
        {"records_received", report.records_received},
        {"records_accepted", report.records_accepted},
        {"records_rejected", report.records_rejected},
        {"errors", errs_arr}
      };
      set_cors_and_json(req, res, 200, body);
    } catch (const std::exception&) {
      set_cors_and_json(req, res, 500, {{"error", "Failed to process uploaded dataset"}});
    }
  });

  // 9. Get Upload Report: GET /api/v1/uploads/:upload_id
  svr.Get(R"(/api/v1/uploads/([^/]+))", [=](const httplib::Request& req, httplib::Response& res) {
    try {
      std::string upload_id = req.matches[1];
      auto report_opt = store->getUploadReport(upload_id);
      if (!report_opt) {
        set_cors_and_json(req, res, 404, {{"error", "Upload report not found"}});
        return;
      }

      const auto& report = *report_opt;
      json errs_arr = json::array();
      for (const auto& err : report.errors) {
        errs_arr.push_back({
          {"record", err.record},
          {"field", err.field},
          {"message", err.message}
        });
      }

      json body = {
        {"upload_id", report.upload_id},
        {"status", report.status},
        {"format", report.format},
        {"records_received", report.records_received},
        {"records_accepted", report.records_accepted},
        {"records_rejected", report.records_rejected},
        {"errors", errs_arr}
      };
      set_cors_and_json(req, res, 200, body);
    } catch (const std::exception&) {
      set_cors_and_json(req, res, 500, {{"error", "Unable to retrieve upload report"}});
    }
  });

  // 10. Confirm Upload Batch Processing: POST /api/v1/sessions/:session_id/uploads/:upload_id/confirm
  svr.Post(R"(/api/v1/sessions/([^/]+)/uploads/([^/]+)/confirm)", [=](const httplib::Request& req, httplib::Response& res) {
    try {
      std::string session_id = req.matches[1];
      std::string upload_id = req.matches[2];

      std::vector<uint64_t> weights = config.default_weights;
      if (!req.body.empty()) {
        json payload = json::parse(req.body);
        if (!payload.is_object()) {
          set_cors_and_json(req, res, 400, {{"error", "Request body must be a JSON object"}});
          return;
        }
        if (payload.contains("weights")) {
          if (!payload["weights"].is_array() || payload["weights"].size() != 3) {
            set_cors_and_json(req, res, 400, {{"error", "weights must be a 3-element array of integers"}});
            return;
          }
          weights.clear();
          for (const auto& w : payload["weights"]) {
            if (!w.is_number_integer()) {
              set_cors_and_json(req, res, 400, {{"error", "Weight values must be integers between 0 and 96"}});
              return;
            }
            int64_t val = w.get<int64_t>();
            if (val < 0 || val >= static_cast<int64_t>(config.field_modulus)) {
              set_cors_and_json(req, res, 400, {{"error", "Weight values must be between 0 and 96"}});
              return;
            }
            weights.push_back(static_cast<uint64_t>(val));
          }
        }
      }

      auto job_opt = upload_service->confirmBatchJob(session_id, upload_id, weights);
      if (!job_opt) {
        set_cors_and_json(req, res, 404, {{"error", "Failed to initiate batch job or upload not found"}});
        return;
      }

      const auto& job = *job_opt;
      json body = {
        {"job_id", job.job_id},
        {"status", job.status},
        {"records_total", job.records_total},
        {"records_processed", job.records_processed},
        {"elevated_risk_count", job.elevated_risk_count},
        {"low_risk_count", job.low_risk_count},
        {"verifications_passed", job.verifications_passed}
      };
      set_cors_and_json(req, res, 200, body);
    } catch (const json::exception&) {
      set_cors_and_json(req, res, 400, {{"error", "Malformed JSON request payload"}});
    } catch (const std::exception&) {
      set_cors_and_json(req, res, 500, {{"error", "Failed to execute batch job"}});
    }
  });

  // 11. Get Batch Job Status & Results: GET /api/v1/jobs/:job_id
  svr.Get(R"(/api/v1/jobs/([^/]+))", [=](const httplib::Request& req, httplib::Response& res) {
    try {
      std::string job_id = req.matches[1];
      auto job_opt = store->getBatchJob(job_id);
      if (!job_opt) {
        set_cors_and_json(req, res, 404, {{"error", "Job not found"}});
        return;
      }

      const auto& job = *job_opt;
      json results_arr = json::array();
      for (const auto& rec : job.results) {
        results_arr.push_back({
          {"transaction_id", rec.transaction_id},
          {"features", rec.features},
          {"secure_result", rec.secure_result},
          {"expected_plaintext", rec.expected_plaintext},
          {"verified", rec.verified},
          {"risk_level", rec.risk_level}
        });
      }

      json body = {
        {"job_id", job.job_id},
        {"status", job.status},
        {"records_total", job.records_total},
        {"records_processed", job.records_processed},
        {"elevated_risk_count", job.elevated_risk_count},
        {"low_risk_count", job.low_risk_count},
        {"verifications_passed", job.verifications_passed},
        {"results", results_arr}
      };
      set_cors_and_json(req, res, 200, body);
    } catch (const std::exception&) {
      set_cors_and_json(req, res, 500, {{"error", "Unable to retrieve batch job"}});
    }
  });

  // 12. Negative Test Demonstration: GET /api/v1/test/verifier-mismatch
  svr.Get("/api/v1/test/verifier-mismatch", [=](const httplib::Request& req, httplib::Response& res) {
    try {
      bool caught_mismatch = lasc_service->testVerifierMismatchDetection();
      json body = {
        {"test", "LASC Verifier Mismatch Detection"},
        {"deliberate_corruption", true},
        {"mismatch_detected_by_verifier", caught_mismatch},
        {"message", caught_mismatch
                        ? "Success: The LASC Verifier successfully detected an intentionally corrupted expected value"
                        : "Failure: Verifier did not catch discrepancy"}
      };
      set_cors_and_json(req, res, 200, body);
    } catch (const std::exception&) {
      set_cors_and_json(req, res, 500, {{"error", "Verifier test failed"}});
    }
  });
}

} // namespace lasc::demo

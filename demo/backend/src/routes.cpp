#include "api/routes.hpp"
#include "../third_party/json.hpp"
#include <iostream>

namespace lasc::demo {

using json = nlohmann::json;

void register_routes(
    httplib::Server& svr,
    std::shared_ptr<SessionStore> store,
    std::shared_ptr<SessionService> session_service,
    std::shared_ptr<BankService> bank_service,
    std::shared_ptr<ProtocolService> protocol_service,
    std::shared_ptr<UploadService> upload_service,
    std::shared_ptr<LascService> lasc_service) {

  // Global CORS preflight handler
  svr.Options(R"(/.*)", [](const httplib::Request&, httplib::Response& res) {
    res.set_header("Access-Control-Allow-Origin", "*");
    res.set_header("Access-Control-Allow-Methods", "GET, POST, OPTIONS, PUT, DELETE");
    res.set_header("Access-Control-Allow-Headers", "Content-Type, Authorization, X-Participant-Token");
    res.status = 204;
  });

  auto set_cors_and_json = [](httplib::Response& res, int status, const json& body) {
    res.status = status;
    res.set_header("Access-Control-Allow-Origin", "*");
    res.set_header("Content-Type", "application/json");
    res.set_content(body.dump(), "application/json");
  };

  // 0. Health check
  svr.Get("/api/v1/health", [=](const httplib::Request&, httplib::Response& res) {
    json body = {
      {"status", "ok"},
      {"library", "Linear Algebra Library for Secure Computation (LASC) C++17"},
      {"default_modulus", 97},
      {"simulation_disclosure", "Centralized web demonstration layer for multi-party protocol simulation"}
    };
    set_cors_and_json(res, 200, body);
  });

  // 1. Create Session: POST /api/v1/sessions
  svr.Post("/api/v1/sessions", [=](const httplib::Request& req, httplib::Response& res) {
    try {
      json payload = json::parse(req.body.empty() ? "{}" : req.body);
      std::string label = payload.value("label", "Cross-Bank Fraud Demo");
      std::size_t participant_count = payload.value("participant_count", 3);
      std::string computation = payload.value("computation", "private_inner_product");
      uint64_t field_modulus = payload.value("field_modulus", 97);

      auto created = session_service->createSession(label, participant_count, computation, field_modulus);
      if (!created) {
        set_cors_and_json(res, 500, {{"error", "Failed to create session"}});
        return;
      }

      // Also get Bank A's token
      auto session = store->getSession(created->session_id);
      std::string bank_a_token = "";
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
      set_cors_and_json(res, 201, body);
    } catch (const std::exception& e) {
      set_cors_and_json(res, 400, {{"error", "Malformed request payload: " + std::string(e.what())}});
    }
  });

  // 2. Join Session: POST /api/v1/sessions/:session_id/join or POST /api/v1/sessions/join
  auto handle_join = [=](const std::string& session_id, const httplib::Request& req, httplib::Response& res) {
    try {
      json payload = json::parse(req.body);
      std::string join_code = payload.value("join_code", "");
      std::string label = payload.value("participant_label", "");

      if (join_code.empty()) {
        set_cors_and_json(res, 400, {{"error", "Missing join_code"}});
        return;
      }

      auto join_res = session_service->joinSession(session_id, join_code, label);
      if (!join_res) {
        set_cors_and_json(res, 404, {{"error", "Invalid session, wrong join code, or session is full/closed"}});
        return;
      }

      json body = {
        {"session_id", join_res->session_id},
        {"participant_id", join_res->participant_id},
        {"participant_token", join_res->participant_token},
        {"participant_label", join_res->label},
        {"status", join_res->status}
      };
      set_cors_and_json(res, 200, body);
    } catch (const std::exception& e) {
      set_cors_and_json(res, 400, {{"error", "Malformed request payload"}});
    }
  };

  svr.Post(R"(/api/v1/sessions/([^/]+)/join)", [=](const httplib::Request& req, httplib::Response& res) {
    handle_join(req.matches[1], req, res);
  });

  svr.Post("/api/v1/sessions/join", [=](const httplib::Request& req, httplib::Response& res) {
    handle_join("", req, res);
  });

  // 2b. List Sessions & Dashboard Metrics: GET /api/v1/sessions
  svr.Get("/api/v1/sessions", [=](const httplib::Request&, httplib::Response& res) {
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
    set_cors_and_json(res, 200, body);
  });

  // 3. Get Session Status: GET /api/v1/sessions/:session_id
  svr.Get(R"(/api/v1/sessions/([^/]+))", [=](const httplib::Request& req, httplib::Response& res) {
    std::string session_id = req.matches[1];
    auto session_opt = session_service->getSession(session_id);
    if (!session_opt) {
      set_cors_and_json(res, 404, {{"error", "Session not found"}});
      return;
    }

    const auto& session = *session_opt;
    json participants_arr = json::array();
    for (const auto& [id, p] : session.participants) {
      // Intentionally omit private input values to maintain privacy boundary
      participants_arr.push_back({
        {"participant_id", p.participant_id},
        {"label", p.label},
        {"status", participant_status_to_string(p.status)},
        {"has_input", p.has_input}
      });
    }

    json body = {
      {"session_id", session.session_id},
      {"label", session.label},
      {"status", session_status_to_string(session.status)},
      {"participant_count", session.participant_count},
      {"computation", session.computation},
      {"field_modulus", session.field_modulus},
      {"can_start", session.can_start()},
      {"participants", participants_arr}
    };
    set_cors_and_json(res, 200, body);
  });

  // 4. Submit Local Input: POST /api/v1/sessions/:session_id/participants/:participant_id/input
  svr.Post(R"(/api/v1/sessions/([^/]+)/participants/([^/]+)/input)", [=](const httplib::Request& req, httplib::Response& res) {
    std::string session_id = req.matches[1];
    std::string participant_id = req.matches[2];

    try {
      json payload = json::parse(req.body);

      // Option A: Raw transaction record
      if (payload.contains("transaction") && payload["transaction"].is_object()) {
        auto tx_json = payload["transaction"];
        RawTransaction tx;
        tx.transaction_id = tx_json.value("transaction_id", "TX-LOCAL");
        tx.amount = tx_json.value("amount", 0.0);
        tx.usual_amount = tx_json.value("usual_amount", 0.0);
        tx.transactions_last_hour = tx_json.value("transactions_last_hour", 0);
        tx.new_recipient = tx_json.value("new_recipient", false);

        auto submit_res = bank_service->submitTransaction(session_id, participant_id, tx);
        if (!submit_res.accepted) {
          set_cors_and_json(res, 400, {{"error", submit_res.message}});
          return;
        }

        json body = {
          {"accepted", true},
          {"features", submit_res.features},
          {"status", submit_res.status},
          {"message", submit_res.message}
        };
        set_cors_and_json(res, 200, body);
        return;
      }

      // Option B: Private vector (e.g. weights for Bank B or pre-encoded vector)
      if (payload.contains("vector") && payload["vector"].is_array()) {
        std::vector<uint64_t> vec;
        for (const auto& el : payload["vector"]) {
          vec.push_back(el.get<uint64_t>());
        }

        auto submit_res = bank_service->submitPrivateVector(session_id, participant_id, vec);
        if (!submit_res.accepted) {
          set_cors_and_json(res, 400, {{"error", submit_res.message}});
          return;
        }

        json body = {
          {"accepted", true},
          {"features", submit_res.features},
          {"status", submit_res.status},
          {"message", submit_res.message}
        };
        set_cors_and_json(res, 200, body);
        return;
      }

      set_cors_and_json(res, 400, {{"error", "Request must contain either 'transaction' or 'vector'"}});
    } catch (const std::exception& e) {
      set_cors_and_json(res, 400, {{"error", "Malformed input payload: " + std::string(e.what())}});
    }
  });

  // 5. Start Secure Computation: POST /api/v1/sessions/:session_id/compute
  svr.Post(R"(/api/v1/sessions/([^/]+)/compute)", [=](const httplib::Request& req, httplib::Response& res) {
    std::string session_id = req.matches[1];
    auto compute_res = protocol_service->runComputation(session_id);

    if (!compute_res.success) {
      set_cors_and_json(res, 409, {{"error", compute_res.message}});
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
    set_cors_and_json(res, 200, body);
  });

  // 6. Get Result: GET /api/v1/sessions/:session_id/result
  svr.Get(R"(/api/v1/sessions/([^/]+)/result)", [=](const httplib::Request& req, httplib::Response& res) {
    std::string session_id = req.matches[1];
    auto res_opt = protocol_service->getResult(session_id);
    if (!res_opt) {
      set_cors_and_json(res, 404, {{"error", "Result not yet available or computation not run"}});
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
    set_cors_and_json(res, 200, body);
  });

  // 7. Close Session: POST /api/v1/sessions/:session_id/close
  svr.Post(R"(/api/v1/sessions/([^/]+)/close)", [=](const httplib::Request& req, httplib::Response& res) {
    std::string session_id = req.matches[1];
    if (session_service->closeSession(session_id)) {
      set_cors_and_json(res, 200, {{"status", "closed"}});
    } else {
      set_cors_and_json(res, 404, {{"error", "Session not found"}});
    }
  });

  // 8. File Uploads (CSV/JSON): POST /api/v1/sessions/:session_id/participants/:participant_id/uploads
  svr.Post(R"(/api/v1/sessions/([^/]+)/participants/([^/]+)/uploads)", [=](const httplib::Request& req, httplib::Response& res) {
    std::string session_id = req.matches[1];
    std::string participant_id = req.matches[2];

    std::string file_content;
    std::string format_hint;

    // Check if multipart form
    if (req.is_multipart_form_data()) {
      if (req.has_file("file")) {
        auto file = req.get_file_value("file");
        file_content = file.content;
        std::string filename = file.filename;
        if (filename.find(".json") != std::string::npos) format_hint = "json";
        else if (filename.find(".csv") != std::string::npos) format_hint = "csv";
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
      set_cors_and_json(res, 400, {{"error", "Empty upload file"}});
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
    set_cors_and_json(res, 200, body);
  });

  // 9. Get Upload Report: GET /api/v1/uploads/:upload_id
  svr.Get(R"(/api/v1/uploads/([^/]+))", [=](const httplib::Request& req, httplib::Response& res) {
    std::string upload_id = req.matches[1];
    auto report_opt = store->getUploadReport(upload_id);
    if (!report_opt) {
      set_cors_and_json(res, 404, {{"error", "Upload report not found"}});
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
    set_cors_and_json(res, 200, body);
  });

  // 10. Confirm Upload Batch Processing: POST /api/v1/sessions/:session_id/uploads/:upload_id/confirm
  svr.Post(R"(/api/v1/sessions/([^/]+)/uploads/([^/]+)/confirm)", [=](const httplib::Request& req, httplib::Response& res) {
    std::string session_id = req.matches[1];
    std::string upload_id = req.matches[2];

    std::vector<uint64_t> weights = {2, 3, 5};
    if (!req.body.empty()) {
      try {
        json payload = json::parse(req.body);
        if (payload.contains("weights") && payload["weights"].is_array()) {
          weights.clear();
          for (const auto& w : payload["weights"]) {
            weights.push_back(w.get<uint64_t>());
          }
        }
      } catch (...) {}
    }

    auto job_opt = upload_service->confirmBatchJob(session_id, upload_id, weights);
    if (!job_opt) {
      set_cors_and_json(res, 404, {{"error", "Failed to initiate batch job or upload not found"}});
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
    set_cors_and_json(res, 200, body);
  });

  // 11. Get Batch Job Status & Results: GET /api/v1/jobs/:job_id
  svr.Get(R"(/api/v1/jobs/([^/]+))", [=](const httplib::Request& req, httplib::Response& res) {
    std::string job_id = req.matches[1];
    auto job_opt = store->getBatchJob(job_id);
    if (!job_opt) {
      set_cors_and_json(res, 404, {{"error", "Job not found"}});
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
    set_cors_and_json(res, 200, body);
  });

  // 12. Negative Test Demonstration: GET /api/v1/test/verifier-mismatch
  svr.Get("/api/v1/test/verifier-mismatch", [=](const httplib::Request&, httplib::Response& res) {
    bool caught_mismatch = lasc_service->testVerifierMismatchDetection();
    json body = {
      {"test", "LASC Verifier Mismatch Detection"},
      {"deliberate_corruption", true},
      {"mismatch_detected_by_verifier", caught_mismatch},
      {"message", caught_mismatch
                      ? "Success: The LASC Verifier successfully detected an intentionally corrupted expected value"
                      : "Failure: Verifier did not catch discrepancy"}
    };
    set_cors_and_json(res, 200, body);
  });
}

} // namespace lasc::demo

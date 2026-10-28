#include <cassert>
#include <iostream>
#include "lasc_adapter/lasc_service.hpp"

using namespace lasc::demo;

void run_lasc_integration_tests() {
  LascService lasc(97);

  // Test 1: Specification Baseline Scenario (3 parties)
  // Bank A: [10, 8, 1]
  // Bank B: [2, 3, 5]
  // Expected Dot Product: 10*2 + 8*3 + 1*5 = 49 (mod 97)
  {
    std::vector<uint64_t> x = {10, 8, 1};
    std::vector<uint64_t> w = {2, 3, 5};
    AnalysisResult res = lasc.runPrivateInnerProduct(x, w, 3, 35);

    assert(res.secure_result == 49);
    assert(res.expected_plaintext == 49);
    assert(res.verification.performed);
    assert(res.verification.matches_plaintext);
    assert(res.risk_level == "ELEVATED_RISK"); // 49 >= 35
  }

  // Test 2: 2-Party Private Inner Product
  {
    std::vector<uint64_t> x = {1, 2, 0};
    std::vector<uint64_t> w = {2, 3, 5};
    // 1*2 + 2*3 + 0*5 = 2 + 6 = 8
    AnalysisResult res = lasc.runPrivateInnerProduct(x, w, 2, 35);

    assert(res.secure_result == 8);
    assert(res.expected_plaintext == 8);
    assert(res.verification.matches_plaintext);
    assert(res.risk_level == "LOW_RISK"); // 8 < 35
  }

  // Test 3: Secure Addition
  {
    std::vector<uint64_t> a = {10, 20, 30};
    std::vector<uint64_t> b = {5, 10, 15};
    AnalysisResult res = lasc.runSecureAddition(a, b, 3);

    assert(res.verification.matches_plaintext);
    assert(res.secure_result == (15 + 30 + 45) % 97);
  }

  // Test 4: Verifier Mismatch Detection (Jury Negative Test)
  {
    bool detected = lasc.testVerifierMismatchDetection();
    assert(detected == true);
  }
}

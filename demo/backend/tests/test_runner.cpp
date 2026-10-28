#include <iostream>
#include <string>
#include <vector>
#include <functional>
#include <cassert>

// Test declarations
void run_feature_engineering_tests();
void run_lasc_integration_tests();
void run_upload_tests();
void run_session_tests();

int main() {
  std::cout << "====================================================================\n";
  std::cout << "       RUNNING LASC WEB DEMO C++ BACKEND AUTOMATED TEST SUITE        \n";
  std::cout << "====================================================================\n\n";

  int suites_passed = 0;
  int total_suites = 4;

  try {
    std::cout << "[SUITE 1/4] Feature Engineering Tests...\n";
    run_feature_engineering_tests();
    std::cout << "  -> PASSED\n\n";
    suites_passed++;
  } catch (const std::exception& e) {
    std::cerr << "  -> FAILED: " << e.what() << "\n\n";
  }

  try {
    std::cout << "[SUITE 2/4] LASC Secure Computation & Verifier Integration Tests...\n";
    run_lasc_integration_tests();
    std::cout << "  -> PASSED\n\n";
    suites_passed++;
  } catch (const std::exception& e) {
    std::cerr << "  -> FAILED: " << e.what() << "\n\n";
  }

  try {
    std::cout << "[SUITE 3/4] Batch CSV/JSON Upload & Validation Tests...\n";
    run_upload_tests();
    std::cout << "  -> PASSED\n\n";
    suites_passed++;
  } catch (const std::exception& e) {
    std::cerr << "  -> FAILED: " << e.what() << "\n\n";
  }

  try {
    std::cout << "[SUITE 4/4] Multi-Bank Session & Isolation Tests...\n";
    run_session_tests();
    std::cout << "  -> PASSED\n\n";
    suites_passed++;
  } catch (const std::exception& e) {
    std::cerr << "  -> FAILED: " << e.what() << "\n\n";
  }

  std::cout << "====================================================================\n";
  std::cout << "  TEST SUMMARY: " << suites_passed << " / " << total_suites << " test suites passed.\n";
  std::cout << "====================================================================\n";

  return (suites_passed == total_suites) ? 0 : 1;
}

#ifndef LASC_WORKLET2_TEST_CLI_HPP_
#define LASC_WORKLET2_TEST_CLI_HPP_

#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace test_cli {

struct TestCase {
  std::string name;
  std::function<bool()> run;
};

template <typename T>
std::string render(const T& value) {
  std::ostringstream out;
  out << value;
  return out.str();
}

inline std::string indent(const std::string& text) {
  std::istringstream lines(text);
  std::ostringstream out;
  std::string line;
  bool first = true;
  while (std::getline(lines, line)) {
    if (!first) out << '\n';
    out << "    " << line;
    first = false;
  }
  return out.str();
}

template <typename Expected, typename Actual>
bool report(const std::string& name, const std::string& input,
            const Expected& expected, const Actual& actual, bool passed) {
  std::cout << "\n+------------------------------------------------------------\n"
            << "| " << name << "\n"
            << "+------------------------------------------------------------\n"
            << "  Input / original:\n" << indent(input) << '\n'
            << "  Expected:\n" << indent(render(expected)) << '\n'
            << "  Actual:\n" << indent(render(actual)) << '\n'
            << "  Result: " << (passed ? "PASS" : "FAIL") << '\n';
  return passed;
}

template <typename Exception, typename Callable>
bool expect_exception(Callable&& callable, std::string& actual) {
  try {
    callable();
    actual = "No exception thrown";
  } catch (const Exception& error) {
    actual = std::string("Expected exception: ") + error.what();
    return true;
  } catch (const std::exception& error) {
    actual = std::string("Unexpected exception: ") + error.what();
  }
  return false;
}

inline int run_menu(const std::string& title, const std::vector<TestCase>& cases) {
  std::cout << "\n============================================================\n"
            << "  " << title << "\n"
            << "============================================================\n"
            << "Choose a test to run:\n"
            << "  0) Run all tests\n";
  for (std::size_t i = 0; i < cases.size(); ++i) {
    std::cout << "  " << (i + 1) << ") " << cases[i].name << '\n';
  }
  std::cout << "  q) Quit\n"
            << "Selection (press Enter to run all): " << std::flush;

  std::string choice;
  const bool has_input = static_cast<bool>(std::getline(std::cin, choice));
  if (has_input && (choice == "q" || choice == "Q")) {
    std::cout << "Exited without running tests.\n";
    return 0;
  }

  std::size_t selected = 0;
  if (has_input && !choice.empty() && choice != "0") {
    try {
      std::size_t parsed = 0;
      selected = static_cast<std::size_t>(std::stoul(choice, &parsed));
      if (parsed != choice.size() || selected == 0 || selected > cases.size()) {
        throw std::out_of_range("selection");
      }
    } catch (const std::exception&) {
      std::cout << "Invalid selection; running the full suite instead.\n";
      selected = 0;
    }
  }

  std::size_t passed = 0;
  const std::size_t first = selected == 0 ? 0 : selected - 1;
  const std::size_t last = selected == 0 ? cases.size() : selected;
  for (std::size_t i = first; i < last; ++i) {
    if (cases[i].run()) ++passed;
  }

  const std::size_t executed = last - first;
  std::cout << "\n============================================================\n"
            << "  Summary: " << passed << '/' << executed << " passed";
  if (passed == executed) {
    std::cout << " — ALL SELECTED TESTS PASSED\n";
  } else {
    std::cout << " — FAILURES DETECTED\n";
  }
  std::cout << "============================================================\n";
  return passed == executed ? 0 : 1;
}

}  // namespace test_cli

#endif
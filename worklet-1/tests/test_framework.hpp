#ifndef LASC_TEST_FRAMEWORK_HPP_
#define LASC_TEST_FRAMEWORK_HPP_

#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <exception>
#include <functional>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace lasc::test {

namespace detail {

// SFINAE check for streamable types
template <typename T, typename = void>
struct is_streamable : std::false_type {};

template <typename T>
struct is_streamable<T, std::void_t<decltype(std::declval<std::ostream&>() << std::declval<const T&>())>> : std::true_type {};

template <typename T>
std::string to_repr(const T& val) {
  if constexpr (is_streamable<T>::value) {
    std::ostringstream oss;
    oss << val;
    return oss.str();
  } else {
    return "<unprintable>";
  }
}

// Safe equality comparison avoiding -Wsign-compare warnings
template <typename T, typename U>
constexpr bool safe_equals(const T& a, const U& b) {
  if constexpr (std::is_integral_v<T> && std::is_integral_v<U>) {
    if constexpr (std::is_signed_v<T> == std::is_signed_v<U>) {
      return a == b;
    } else if constexpr (std::is_signed_v<T>) {
      return a >= 0 && static_cast<std::make_unsigned_t<T>>(a) == b;
    } else {
      return b >= 0 && a == static_cast<std::make_unsigned_t<U>>(b);
    }
  } else {
    return a == b;
  }
}

}  // namespace detail

class TestRegistry {
 public:
  struct TestCase {
    std::string name;
    std::function<void()> func;
  };

  static TestRegistry& instance() {
    static TestRegistry registry;
    return registry;
  }

  void register_test(const std::string& name, std::function<void()> func) {
    tests_.push_back({name, std::move(func)});
  }

  void inc_assert() noexcept {
    ++total_asserts_;
  }

  void set_current_seed(uint64_t s) noexcept {
    current_seed_ = s;
  }

  uint64_t current_seed() const noexcept {
    return current_seed_;
  }

  int run_all(int argc = 0, char** argv = nullptr) {
    bool list_only = false;
    bool verbose = false;
    std::string filter;

    for (int i = 1; i < argc; ++i) {
      std::string arg = argv[i];
      if (arg == "--list") {
        list_only = true;
      } else if (arg == "--verbose" || arg == "-v") {
        verbose = true;
      } else if (arg == "--filter" && i + 1 < argc) {
        filter = argv[++i];
      }
    }

    if (list_only) {
      for (const auto& test : tests_) {
        std::cout << test.name << "\n";
      }
      return 0;
    }

    int passed = 0;
    int failed = 0;
    total_asserts_ = 0;

    std::cout << "========================================\n";
    std::cout << "      LASC Library Test Suite          \n";
    std::cout << "========================================\n\n";

    for (const auto& test : tests_) {
      if (!filter.empty() && test.name.find(filter) == std::string::npos) {
        continue;
      }

      if (verbose) {
        std::cout << "[ RUN      ] " << test.name << "\n";
      }
      try {
        test.func();
        if (verbose) {
          std::cout << "[       OK ] " << test.name << "\n";
        }
        ++passed;
      } catch (const std::exception& e) {
        std::cout << "[  FAILED  ] " << test.name << "\n";
        std::cout << "  Error: " << e.what() << "\n";
        if (current_seed_ != 0) {
          std::cout << "  Active Seed: 0x" << std::hex << current_seed_ << std::dec << "\n";
        }
        ++failed;
      } catch (...) {
        std::cout << "[  FAILED  ] " << test.name << "\n";
        std::cout << "  Error: Unknown non-std::exception escaped test\n";
        if (current_seed_ != 0) {
          std::cout << "  Active Seed: 0x" << std::hex << current_seed_ << std::dec << "\n";
        }
        ++failed;
      }
    }

    int executed = passed + failed;
    std::cout << "\n========================================\n";
    std::cout << " Results: " << passed << " passed, " << failed << " failed.\n";
    std::cout << "tests=" << executed
              << " asserts=" << total_asserts_
              << " failures=" << failed
              << " seed=0x" << std::hex << current_seed_ << std::dec << "\n";
    std::cout << "========================================\n";

    return failed == 0 ? 0 : 1;
  }

 private:
  TestRegistry() {
    const char* env_seed = std::getenv("LASC_TEST_SEED");
    if (env_seed && *env_seed) {
      current_seed_ = std::strtoull(env_seed, nullptr, 0);
    } else {
      current_seed_ = 0x9E3779B97F4A7C15ULL;
    }
  }

  std::vector<TestCase> tests_;
  uint64_t current_seed_{0x9E3779B97F4A7C15ULL};
  size_t total_asserts_{0};
};

}  // namespace lasc::test

// Assertions

#define ASSERT_TRUE(condition) \
  do { \
    ::lasc::test::TestRegistry::instance().inc_assert(); \
    if (!(condition)) { \
      throw std::runtime_error(std::string(__FILE__) + ":" + std::to_string(__LINE__) + \
                               ": Assertion failed: " #condition); \
    } \
  } while (0)

#define ASSERT_FALSE(condition) \
  do { \
    ::lasc::test::TestRegistry::instance().inc_assert(); \
    if (condition) { \
      throw std::runtime_error(std::string(__FILE__) + ":" + std::to_string(__LINE__) + \
                               ": Assertion failed (expected false): " #condition); \
    } \
  } while (0)

#define ASSERT_EQUALS(actual, expected) \
  do { \
    ::lasc::test::TestRegistry::instance().inc_assert(); \
    auto act = (actual); \
    auto exp = (expected); \
    if (!::lasc::test::detail::safe_equals(act, exp)) { \
      throw std::runtime_error(std::string(__FILE__) + ":" + std::to_string(__LINE__) + \
                               ": Assertion failed: " #actual " == " #expected \
                               " [Got: " + ::lasc::test::detail::to_repr(act) + \
                               ", Expected: " + ::lasc::test::detail::to_repr(exp) + "]"); \
    } \
  } while (0)

#define ASSERT_NOT_EQUALS(actual, expected) \
  do { \
    ::lasc::test::TestRegistry::instance().inc_assert(); \
    auto act = (actual); \
    auto exp = (expected); \
    if (::lasc::test::detail::safe_equals(act, exp)) { \
      throw std::runtime_error(std::string(__FILE__) + ":" + std::to_string(__LINE__) + \
                               ": Assertion failed (expected !=): " #actual " != " #expected \
                               " [Both were: " + ::lasc::test::detail::to_repr(act) + "]"); \
    } \
  } while (0)

#define ASSERT_NEAR(actual, expected, eps) \
  do { \
    ::lasc::test::TestRegistry::instance().inc_assert(); \
    auto act = (actual); \
    auto exp = (expected); \
    auto epsilon = (eps); \
    if (std::abs(act - exp) > epsilon) { \
      throw std::runtime_error(std::string(__FILE__) + ":" + std::to_string(__LINE__) + \
                               ": Assertion failed: |" #actual " - " #expected "| <= " #eps \
                               " [Got: " + ::lasc::test::detail::to_repr(act) + \
                               ", Expected: " + ::lasc::test::detail::to_repr(exp) + \
                               ", Diff: " + ::lasc::test::detail::to_repr(std::abs(act - exp)) + "]"); \
    } \
  } while (0)

#define ASSERT_NO_THROW(statement) \
  do { \
    ::lasc::test::TestRegistry::instance().inc_assert(); \
    try { \
      statement; \
    } catch (const std::exception& e) { \
      throw std::runtime_error(std::string(__FILE__) + ":" + std::to_string(__LINE__) + \
                               ": Assertion failed: Unexpected exception thrown by " #statement \
                               " [" + e.what() + "]"); \
    } catch (...) { \
      throw std::runtime_error(std::string(__FILE__) + ":" + std::to_string(__LINE__) + \
                               ": Assertion failed: Unexpected non-std exception thrown by " #statement); \
    } \
  } while (0)

#define ASSERT_THROWS(statement, exception_type) \
  do { \
    ::lasc::test::TestRegistry::instance().inc_assert(); \
    bool threw_expected = false; \
    try { \
      statement; \
    } catch (const exception_type&) { \
      threw_expected = true; \
    } catch (const std::exception& e) { \
      throw std::runtime_error(std::string(__FILE__) + ":" + std::to_string(__LINE__) + \
                               ": Assertion failed: Expected " #exception_type " but caught different exception from " \
                               #statement " [" + e.what() + "]"); \
    } catch (...) { \
      throw std::runtime_error(std::string(__FILE__) + ":" + std::to_string(__LINE__) + \
                               ": Assertion failed: Expected " #exception_type " but caught unknown exception from " \
                               #statement); \
    } \
    if (!threw_expected) { \
      throw std::runtime_error(std::string(__FILE__) + ":" + std::to_string(__LINE__) + \
                               ": Assertion failed: Expected exception " #exception_type " not thrown by " #statement); \
    } \
  } while (0)

#define ASSERT_THROWS_MSG(statement, exception_type) \
  do { \
    ::lasc::test::TestRegistry::instance().inc_assert(); \
    bool threw_expected = false; \
    try { \
      statement; \
    } catch (const exception_type& e) { \
      threw_expected = true; \
      std::string what_msg = e.what(); \
      if (what_msg.empty()) { \
        throw std::runtime_error(std::string(__FILE__) + ":" + std::to_string(__LINE__) + \
                                 ": Assertion failed: Caught " #exception_type " but what() was empty from " #statement); \
      } \
    } catch (const std::exception& e) { \
      throw std::runtime_error(std::string(__FILE__) + ":" + std::to_string(__LINE__) + \
                               ": Assertion failed: Expected " #exception_type " but caught different exception from " \
                               #statement " [" + e.what() + "]"); \
    } catch (...) { \
      throw std::runtime_error(std::string(__FILE__) + ":" + std::to_string(__LINE__) + \
                               ": Assertion failed: Expected " #exception_type " but caught unknown exception from " \
                               #statement); \
    } \
    if (!threw_expected) { \
      throw std::runtime_error(std::string(__FILE__) + ":" + std::to_string(__LINE__) + \
                               ": Assertion failed: Expected exception " #exception_type " not thrown by " #statement); \
    } \
  } while (0)

// TEST_CASE macro supporting both 1 argument: TEST_CASE(TestName)
// and 2 arguments: TEST_CASE(SuiteName, TestName)
#define LASC_TEST_CASE_1(test_name) \
  void test_name(); \
  struct Register_##test_name { \
    Register_##test_name() { \
      ::lasc::test::TestRegistry::instance().register_test(#test_name, test_name); \
    } \
  } init_##test_name; \
  void test_name()

#define LASC_TEST_CASE_2(suite_name, test_name) \
  void suite_name##_##test_name(); \
  struct Register_##suite_name##_##test_name { \
    Register_##suite_name##_##test_name() { \
      ::lasc::test::TestRegistry::instance().register_test(#suite_name "." #test_name, suite_name##_##test_name); \
    } \
  } init_##suite_name##_##test_name; \
  void suite_name##_##test_name()

#define LASC_ARG3(_1, _2, _3, ...) _3
#define TEST_CASE(...) LASC_ARG3(__VA_ARGS__, LASC_TEST_CASE_2, LASC_TEST_CASE_1, 0)(__VA_ARGS__)

#endif  // LASC_TEST_FRAMEWORK_HPP_
#ifndef LASC_TEST_FRAMEWORK_HPP_
#define LASC_TEST_FRAMEWORK_HPP_

#include <iostream>
#include <string>
#include <vector>
#include <functional>

namespace lasc::test {

// Simple assertion macros that throw descriptive errors on failure
#define ASSERT_TRUE(condition) \
    do { \
        if (!(condition)) { \
            throw std::runtime_error("Assertion failed: " #condition); \
        } \
    } while (0)

#define ASSERT_FALSE(condition) \
    do { \
        if (condition) { \
            throw std::runtime_error("Assertion failed (expected false): " #condition); \
        } \
    } while (0)

#define ASSERT_EQUALS(actual, expected) \
    do { \
        auto act = (actual); \
        auto exp = (expected); \
        if (act != exp) { \
            throw std::runtime_error("Assertion failed: " #actual " == " #expected \
                                     " [Got: " + std::to_string(act) + ", Expected: " + std::to_string(exp) + "]"); \
        } \
    } while (0)

#define ASSERT_THROWS(statement, exception_type) \
    do { \
        bool threw = false; \
        try { \
            statement; \
        } catch (const exception_type&) { \
            threw = true; \
        } catch (...) {} \
        if (!threw) { \
            throw std::runtime_error("Assertion failed: Expected exception " #exception_type " not thrown by " #statement); \
        } \
    } while (0)

// Test Suite Manager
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
        tests_.push_back({name, func});
    }

    int run_all() {
        int passed = 0;
        int failed = 0;

        std::cout << "========================================\n";
        std::cout << "      LASC Library Test Suite          \n";
        std::cout << "========================================\n\n";

        for (const auto& test : tests_) {
            std::cout << "[ RUN      ] " << test.name << "\n";
            try {
                test.func();
                std::cout << "[       OK ] " << test.name << "\n";
                passed++;
            } catch (const std::exception& e) {
                std::cout << "[  FAILED  ] " << test.name << "\n";
                std::cout << "  Error: " << e.what() << "\n";
                failed++;
            }
        }

        std::cout << "\n========================================\n";
        std::cout << " Results: " << passed << " passed, " << failed << " failed.\n";
        std::cout << "========================================\n";

        return failed == 0 ? 0 : 1;
    }

 private:
    TestRegistry() = default;
    std::vector<TestCase> tests_;
};

// Helper macro to register tests cleanly
#define TEST_CASE(suite_name, test_name) \
    void suite_name##_##test_name(); \
    struct Register_##suite_name##_##test_name { \
        Register_##suite_name##_##test_name() { \
            lasc::test::TestRegistry::instance().register_test(#suite_name "." #test_name, suite_name##_##test_name); \
        } \
    } init_##suite_name##_##test_name; \
    void suite_name##_##test_name()

}  // namespace lasc::test

#endif  // LASC_TEST_FRAMEWORK_HPP_
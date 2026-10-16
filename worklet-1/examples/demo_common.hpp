#ifndef LASC_DEMO_COMMON_HPP_
#define LASC_DEMO_COMMON_HPP_

#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

namespace lasc::demo {

class DemoRunner {
 public:
  static DemoRunner& instance() {
    static DemoRunner runner;
    return runner;
  }

  void banner(const std::string& title) {
    std::cout << "================================================================================\n";
    std::cout << "  " << title << "\n";
    std::cout << "================================================================================\n\n";
  }

  void section(const std::string& title) {
    std::cout << "\n--- " << title << " ---\n";
  }

  template <typename K, typename V>
  void kv(const K& key, const V& val) {
    std::cout << "  " << std::left << std::setw(28) << key << ": " << val << "\n";
  }

  bool check(const std::string& label, bool condition) {
    ++total_checks_;
    if (condition) {
      std::cout << "  [PASS] " << label << "\n";
      return true;
    } else {
      std::cout << "  [FAIL] " << label << "\n";
      ++failed_checks_;
      return false;
    }
  }

  int finish() {
    std::cout << "\n================================================================================\n";
    std::cout << "SUMMARY: " << total_checks_ << " checks, " << failed_checks_ << " failed\n";
    std::cout << "================================================================================\n";
    return failed_checks_ == 0 ? 0 : 1;
  }

 private:
  DemoRunner() = default;
  size_t total_checks_{0};
  size_t failed_checks_{0};
};

inline void banner(const std::string& title) {
  DemoRunner::instance().banner(title);
}

inline void section(const std::string& title) {
  DemoRunner::instance().section(title);
}

template <typename K, typename V>
inline void kv(const K& key, const V& val) {
  DemoRunner::instance().kv(key, val);
}

inline bool check(const std::string& label, bool condition) {
  return DemoRunner::instance().check(label, condition);
}

inline int finish() {
  return DemoRunner::instance().finish();
}

template <typename MatType>
void print_matrix(const std::string& name, const MatType& mat) {
  std::cout << "  " << name << " (" << mat.rows() << "x" << mat.cols() << "):\n";
  for (size_t i = 0; i < mat.rows(); ++i) {
    std::cout << "    [";
    for (size_t j = 0; j < mat.cols(); ++j) {
      std::cout << std::setw(6) << mat(i, j);
    }
    std::cout << " ]\n";
  }
}

template <typename VecType>
void print_vector(const std::string& name, const VecType& vec) {
  std::cout << "  " << name << " (dim " << vec.size() << "): [";
  for (size_t i = 0; i < vec.size(); ++i) {
    std::cout << (i == 0 ? " " : ", ") << vec[i];
  }
  std::cout << " ]\n";
}

struct Timer {
  std::chrono::high_resolution_clock::time_point start{std::chrono::high_resolution_clock::now()};

  double ms() const {
    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double, std::milli>(end - start).count();
  }
};

template <typename F>
void dispatch_prime(uint64_t p, F&& f) {
  switch (p) {
    case 7ULL: f(std::integral_constant<uint64_t, 7ULL>{}); break;
    case 11ULL: f(std::integral_constant<uint64_t, 11ULL>{}); break;
    case 13ULL: f(std::integral_constant<uint64_t, 13ULL>{}); break;
    case 101ULL: f(std::integral_constant<uint64_t, 101ULL>{}); break;
    case 65537ULL: f(std::integral_constant<uint64_t, 65537ULL>{}); break;
    case 998244353ULL: f(std::integral_constant<uint64_t, 998244353ULL>{}); break;
    case 1000000007ULL: f(std::integral_constant<uint64_t, 1000000007ULL>{}); break;
    case 2147483647ULL: f(std::integral_constant<uint64_t, 2147483647ULL>{}); break;
    case 2305843009213693951ULL: f(std::integral_constant<uint64_t, 2305843009213693951ULL>{}); break;
    case 9223372036854775783ULL: f(std::integral_constant<uint64_t, 9223372036854775783ULL>{}); break;
    default:
      std::cerr << "Error: Prime " << p << " is not in the demo dispatch table.\n";
      std::cerr << "Supported primes: 7, 11, 13, 101, 65537, 998244353, 1000000007, 2147483647, 2305843009213693951, 9223372036854775783\n";
      std::exit(2);
  }
}

}  // namespace lasc::demo

#endif  // LASC_DEMO_COMMON_HPP_

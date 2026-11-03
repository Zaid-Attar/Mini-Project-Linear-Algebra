#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <chrono>
#include <lasc/lasc.hpp>

namespace {

std::vector<std::string> split(const std::string& s, char delimiter) {
  std::vector<std::string> tokens;
  std::string token;
  std::istringstream tokenStream(s);
  while (std::getline(tokenStream, token, delimiter)) {
    if (!token.empty()) {
      tokens.push_back(token);
    }
  }
  return tokens;
}

template <std::uint64_t P>
lasc::Vector<lasc::FieldElement<P>> parse_vector(const std::string& str) {
  auto tokens = split(str, ',');
  lasc::Vector<lasc::FieldElement<P>> vec(tokens.size());
  for (std::size_t i = 0; i < tokens.size(); ++i) {
    vec[i] = lasc::FieldElement<P>(std::stoull(tokens[i]));
  }
  return vec;
}

template <std::uint64_t P>
lasc::Matrix<lasc::FieldElement<P>> parse_matrix(const std::string& str) {
  auto row_tokens = split(str, ';');
  std::vector<std::vector<lasc::FieldElement<P>>> grid;
  for (const auto& r_str : row_tokens) {
    auto col_tokens = split(r_str, ',');
    std::vector<lasc::FieldElement<P>> row;
    for (const auto& c_str : col_tokens) {
      row.push_back(lasc::FieldElement<P>(std::stoull(c_str)));
    }
    grid.push_back(row);
  }
  return lasc::Matrix<lasc::FieldElement<P>>(grid);
}

template <std::uint64_t P>
std::string vector_to_json(const lasc::Vector<lasc::FieldElement<P>>& v) {
  std::ostringstream oss;
  oss << "[";
  for (std::size_t i = 0; i < v.size(); ++i) {
    oss << (i == 0 ? "" : ", ") << v[i].value();
  }
  oss << "]";
  return oss.str();
}

template <std::uint64_t P>
std::string matrix_to_json(const lasc::Matrix<lasc::FieldElement<P>>& m) {
  std::ostringstream oss;
  oss << "[";
  for (std::size_t r = 0; r < m.rows(); ++r) {
    oss << (r == 0 ? "[" : ", [");
    for (std::size_t c = 0; c < m.cols(); ++c) {
      oss << (c == 0 ? "" : ", ") << m(r, c).value();
    }
    oss << "]";
  }
  oss << "]";
  return oss.str();
}

void print_help() {
  std::cout << "LASC Linear Algebra & Secure Computation C++ Engine\n";
  std::cout << "Usage:\n";
  std::cout << "  lasc_cli --demo <similarity|pipeline|showcase>\n";
  std::cout << "  lasc_cli --op dot --v1 \"3,7,2\" --v2 \"4,1,5\" --parties 3 [--json]\n";
  std::cout << "  lasc_cli --op add --v1 \"3,7,2\" --v2 \"4,1,5\" --parties 3 [--json]\n";
  std::cout << "  lasc_cli --op solve --mat \"3,1;1,2\" --vec \"9,8\" [--json]\n";
  std::cout << "  lasc_cli --op matmul --matA \"1,2;3,4\" --matB \"2,0;1,2\" --parties 3 [--json]\n";
  std::cout << "  lasc_cli --op share --val \"42\" --parties 3 [--json]\n";
  std::cout << "  lasc_cli --op salary --salaries \"75,82,91\" [--json]\n";
}

}  // namespace

int main(int argc, char* argv[]) {
  if (argc <= 1) {
    print_help();
    return 0;
  }

  auto start_time = std::chrono::high_resolution_clock::now();

  std::map<std::string, std::string> args;
  bool is_json = false;

  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "--json") {
      is_json = true;
    } else if (arg.rfind("--", 0) == 0 && i + 1 < argc) {
      args[arg.substr(2)] = argv[++i];
    }
  }

  constexpr std::uint64_t P = 97;
  using Field = lasc::FieldElement<P>;

  if (args.count("demo")) {
    std::string demo_name = args["demo"];
    if (demo_name == "similarity") {
      lasc::Vector<Field> a({Field(3), Field(7), Field(2)});
      lasc::Vector<Field> b({Field(4), Field(1), Field(5)});
      auto sA = lasc::share(a, 3);
      auto sB = lasc::share(b, 3);
      Field sec_dot = lasc::private_inner_product(sA, sB);
      Field plain_dot = a.dot(b);

      auto end_time = std::chrono::high_resolution_clock::now();
      auto us = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time).count();

      if (is_json) {
        std::cout << "{\n"
                  << "  \"operation\": \"similarity\",\n"
                  << "  \"engine\": \"Compiled C++17 LASC Library (lasc::SCEngine)\",\n"
                  << "  \"execution_time_us\": " << us << ",\n"
                  << "  \"modulus\": " << P << ",\n"
                  << "  \"vector_a\": [3, 7, 2],\n"
                  << "  \"vector_b\": [4, 1, 5],\n"
                  << "  \"secure_similarity\": " << sec_dot.value() << ",\n"
                  << "  \"plaintext_similarity\": " << plain_dot.value() << ",\n"
                  << "  \"verified\": " << (sec_dot == plain_dot ? "true" : "false") << "\n"
                  << "}\n";
      } else {
        std::cout << "Similarity Demo Complete (C++ engine, " << us << " us). Secure: " << sec_dot << ", Plain: " << plain_dot << "\n";
      }
      return 0;
    } else if (demo_name == "pipeline") {
      lasc::Matrix<Field> A({{Field(3), Field(1)}, {Field(1), Field(2)}});
      lasc::Vector<Field> b({Field(9), Field(8)});
      auto x = lasc::solve(A, b);
      auto shares = lasc::share(x, 3);
      auto recon = lasc::reconstruct(shares);

      auto end_time = std::chrono::high_resolution_clock::now();
      auto us = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time).count();

      if (is_json) {
        std::cout << "{\n"
                  << "  \"operation\": \"pipeline\",\n"
                  << "  \"engine\": \"Compiled C++17 LASC Library (lasc::solve)\",\n"
                  << "  \"execution_time_us\": " << us << ",\n"
                  << "  \"modulus\": " << P << ",\n"
                  << "  \"solution_x\": " << vector_to_json(x) << ",\n"
                  << "  \"reconstructed_x\": " << vector_to_json(recon) << ",\n"
                  << "  \"verified\": " << (x == recon ? "true" : "false") << "\n"
                  << "}\n";
      } else {
        std::cout << "Pipeline Demo Complete (C++ engine, " << us << " us). Solution: " << x << "\n";
      }
      return 0;
    }
  }

  if (args.count("op")) {
    std::string op = args["op"];

    if (op == "dot") {
      std::string v1_str = args.count("v1") ? args["v1"] : "3,7,2";
      std::string v2_str = args.count("v2") ? args["v2"] : "4,1,5";
      std::size_t n_parties = args.count("parties") ? std::stoull(args["parties"]) : 3;

      auto v1 = parse_vector<P>(v1_str);
      auto v2 = parse_vector<P>(v2_str);

      auto s1 = lasc::share(v1, n_parties);
      auto s2 = lasc::share(v2, n_parties);

      Field sec_res = lasc::private_inner_product(s1, s2);
      Field plain_res = v1.dot(v2);

      auto end_time = std::chrono::high_resolution_clock::now();
      auto us = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time).count();

      if (is_json) {
        std::cout << "{\n"
                  << "  \"op\": \"dot\",\n"
                  << "  \"engine\": \"Compiled C++17 LASC Library (lasc::private_inner_product)\",\n"
                  << "  \"execution_time_us\": " << us << ",\n"
                  << "  \"modulus\": " << P << ",\n"
                  << "  \"parties\": " << n_parties << ",\n"
                  << "  \"v1\": " << vector_to_json(v1) << ",\n"
                  << "  \"v2\": " << vector_to_json(v2) << ",\n"
                  << "  \"shares_v1\": [";
        for (std::size_t i = 0; i < n_parties; ++i) {
          std::cout << (i == 0 ? "" : ", ") << vector_to_json(s1[i]);
        }
        std::cout << "],\n  \"shares_v2\": [";
        for (std::size_t i = 0; i < n_parties; ++i) {
          std::cout << (i == 0 ? "" : ", ") << vector_to_json(s2[i]);
        }
        std::cout << "],\n"
                  << "  \"secure_result\": " << sec_res.value() << ",\n"
                  << "  \"plaintext_result\": " << plain_res.value() << ",\n"
                  << "  \"verified\": " << (sec_res == plain_res ? "true" : "false") << "\n"
                  << "}\n";
      } else {
        std::cout << "Dot Product (C++): Secure = " << sec_res.value()
                  << ", Plain = " << plain_res.value() << " (mod " << P << ", " << us << " us)\n";
      }
      return 0;
    }

    if (op == "add") {
      std::string v1_str = args.count("v1") ? args["v1"] : "3,7,2";
      std::string v2_str = args.count("v2") ? args["v2"] : "4,1,5";
      std::size_t n_parties = args.count("parties") ? std::stoull(args["parties"]) : 3;

      auto v1 = parse_vector<P>(v1_str);
      auto v2 = parse_vector<P>(v2_str);

      auto s1 = lasc::share(v1, n_parties);
      auto s2 = lasc::share(v2, n_parties);

      auto sum_shares = lasc::secure_add(s1, s2);
      auto recon_sum = lasc::reconstruct(sum_shares);
      auto plain_sum = v1 + v2;

      auto end_time = std::chrono::high_resolution_clock::now();
      auto us = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time).count();

      if (is_json) {
        std::cout << "{\n"
                  << "  \"op\": \"add\",\n"
                  << "  \"engine\": \"Compiled C++17 LASC Library (lasc::secure_add)\",\n"
                  << "  \"execution_time_us\": " << us << ",\n"
                  << "  \"modulus\": " << P << ",\n"
                  << "  \"parties\": " << n_parties << ",\n"
                  << "  \"v1\": " << vector_to_json(v1) << ",\n"
                  << "  \"v2\": " << vector_to_json(v2) << ",\n"
                  << "  \"reconstructed_sum\": " << vector_to_json(recon_sum) << ",\n"
                  << "  \"plaintext_sum\": " << vector_to_json(plain_sum) << ",\n"
                  << "  \"verified\": " << (recon_sum == plain_sum ? "true" : "false") << "\n"
                  << "}\n";
      } else {
        std::cout << "Secure Add (C++): Reconstructed = " << recon_sum << " (" << us << " us)\n";
      }
      return 0;
    }

    if (op == "solve") {
      std::string mat_str = args.count("mat") ? args["mat"] : "3,1;1,2";
      std::string vec_str = args.count("vec") ? args["vec"] : "9,8";
      std::size_t n_parties = args.count("parties") ? std::stoull(args["parties"]) : 3;

      auto A = parse_matrix<P>(mat_str);
      auto b = parse_vector<P>(vec_str);

      auto det = lasc::determinant(A);
      auto rk = lasc::rank(A);
      auto x = lasc::solve(A, b);
      auto x_shares = lasc::share(x, n_parties);
      auto x_recon = lasc::reconstruct(x_shares);

      auto end_time = std::chrono::high_resolution_clock::now();
      auto us = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time).count();

      if (is_json) {
        std::cout << "{\n"
                  << "  \"op\": \"solve\",\n"
                  << "  \"engine\": \"Compiled C++17 LASC Library (lasc::solve, lasc::determinant, lasc::rank)\",\n"
                  << "  \"execution_time_us\": " << us << ",\n"
                  << "  \"modulus\": " << P << ",\n"
                  << "  \"matrix_A\": " << matrix_to_json(A) << ",\n"
                  << "  \"vector_b\": " << vector_to_json(b) << ",\n"
                  << "  \"determinant\": " << det.value() << ",\n"
                  << "  \"rank\": " << rk << ",\n"
                  << "  \"solution_x\": " << vector_to_json(x) << ",\n"
                  << "  \"shares_x\": [";
        for (std::size_t i = 0; i < n_parties; ++i) {
          std::cout << (i == 0 ? "" : ", ") << vector_to_json(x_shares[i]);
        }
        std::cout << "],\n  \"verified\": " << (x == x_recon ? "true" : "false") << "\n"
                  << "}\n";
      } else {
        std::cout << "Solve Ax = b (C++): x = " << x << " (det=" << det << ", rank=" << rk << ", " << us << " us)\n";
      }
      return 0;
    }

    if (op == "salary") {
      std::string sal_str = args.count("salaries") ? args["salaries"] : "75,82,91";
      auto tokens = split(sal_str, ',');
      std::size_t n = tokens.size();
      std::vector<Field> salaries;
      Field plain_sum = Field::zero();
      for (const auto& t : tokens) {
        Field s(std::stoull(t));
        salaries.push_back(s);
        plain_sum += s;
      }

      std::vector<std::vector<Field>> shares_per_person;
      for (const auto& s : salaries) {
        shares_per_person.push_back(lasc::share(s, n));
      }

      std::vector<Field> party_sums(n, Field::zero());
      for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t k = 0; k < n; ++k) {
          party_sums[i] += shares_per_person[k][i];
        }
      }

      Field total_sum = Field::zero();
      for (std::size_t i = 0; i < n; ++i) {
        total_sum += party_sums[i];
      }

      auto end_time = std::chrono::high_resolution_clock::now();
      auto us = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time).count();

      if (is_json) {
        std::cout << "{\n"
                  << "  \"op\": \"salary\",\n"
                  << "  \"engine\": \"Compiled C++17 LASC Library (lasc::FieldElement, lasc::share)\",\n"
                  << "  \"execution_time_us\": " << us << ",\n"
                  << "  \"modulus\": " << P << ",\n"
                  << "  \"parties\": " << n << ",\n"
                  << "  \"total_sum\": " << total_sum.value() << ",\n"
                  << "  \"plaintext_sum\": " << plain_sum.value() << ",\n"
                  << "  \"verified\": " << (total_sum == plain_sum ? "true" : "false") << "\n"
                  << "}\n";
      } else {
        std::cout << "Salary Sum (C++): " << total_sum.value() << " (" << us << " us)\n";
      }
      return 0;
    }

    if (op == "matmul") {
      std::string matA_str = args.count("matA") ? args["matA"] : "1,2;3,4";
      std::string matB_str = args.count("matB") ? args["matB"] : "2,0;1,2";
      std::size_t n_parties = args.count("parties") ? std::stoull(args["parties"]) : 3;

      auto A = parse_matrix<P>(matA_str);
      auto B = parse_matrix<P>(matB_str);

      auto a_shares = lasc::share(A, n_parties);
      auto b_shares = lasc::share(B, n_parties);

      auto sec_C = lasc::private_matrix_product(a_shares, b_shares);
      auto plain_C = A * B;

      auto end_time = std::chrono::high_resolution_clock::now();
      auto us = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time).count();

      if (is_json) {
        std::cout << "{\n"
                  << "  \"op\": \"matmul\",\n"
                  << "  \"engine\": \"Compiled C++17 LASC Library (lasc::private_matrix_product)\",\n"
                  << "  \"execution_time_us\": " << us << ",\n"
                  << "  \"modulus\": " << P << ",\n"
                  << "  \"parties\": " << n_parties << ",\n"
                  << "  \"secure_matrix_C\": " << matrix_to_json(sec_C) << ",\n"
                  << "  \"plaintext_matrix_C\": " << matrix_to_json(plain_C) << ",\n"
                  << "  \"verified\": " << (sec_C == plain_C ? "true" : "false") << "\n"
                  << "}\n";
      } else {
        std::cout << "Private MatMul Complete (C++ engine, " << us << " us).\n";
      }
      return 0;
    }

    if (op == "share") {
      std::uint64_t val = args.count("val") ? std::stoull(args["val"]) : 42;
      std::size_t n_parties = args.count("parties") ? std::stoull(args["parties"]) : 3;

      Field secret(val);
      auto shares = lasc::share(secret, n_parties);

      auto end_time = std::chrono::high_resolution_clock::now();
      auto us = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time).count();

      if (is_json) {
        std::cout << "{\n"
                  << "  \"op\": \"share\",\n"
                  << "  \"engine\": \"Compiled C++17 LASC Library (lasc::share)\",\n"
                  << "  \"execution_time_us\": " << us << ",\n"
                  << "  \"secret\": " << secret.value() << ",\n"
                  << "  \"modulus\": " << P << ",\n"
                  << "  \"parties\": " << n_parties << ",\n"
                  << "  \"shares\": [";
        for (std::size_t i = 0; i < n_parties; ++i) {
          std::cout << (i == 0 ? "" : ", ") << shares[i].value();
        }
        std::cout << "]\n}\n";
      } else {
        std::cout << "Shares for " << secret.value() << " (C++, " << us << " us): ";
        for (const auto& s : shares) std::cout << s.value() << " ";
        std::cout << "\n";
      }
      return 0;
    }
  }

  print_help();
  return 0;
}

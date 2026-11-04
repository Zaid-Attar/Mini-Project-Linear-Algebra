#include <benchmark/benchmark.h>

#include <cstddef>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <vector>

#include "lasc/determinant.hpp"
#include "lasc/gaussian.hpp"
#include "lasc/inverse.hpp"
#include "lasc/rank.hpp"
#include "lasc/solve.hpp"

using Field = lasc::FieldElement<101>;

namespace {

struct Workload {
  lasc::Matrix<Field> matrix;
  lasc::Vector<Field> rhs;
};

lasc::Matrix<Field> make_dense_matrix(std::size_t n) {
  std::mt19937 generator(0x5EEDu + static_cast<std::uint32_t>(n));
  std::uniform_int_distribution<int> value(0, 100);
  std::vector<std::vector<Field>> values(n, std::vector<Field>(n, Field(0)));
  while (true) {
    for (std::size_t row = 0; row < n; ++row) {
      for (std::size_t col = 0; col < n; ++col) {
        values[row][col] = Field(value(generator));
      }
    }
    const lasc::Matrix<Field> matrix(values);
    if (!lasc::determinant(matrix).is_zero()) {
      return matrix;
    }
  }
}

Workload make_workload(std::size_t n) {
  const auto matrix = make_dense_matrix(n);
  std::vector<Field> expected(n);
  for (std::size_t i = 0; i < n; ++i) {
    expected[i] = Field(static_cast<int>((3 * i + 7) % 101));
  }
  const lasc::Vector<Field> expected_vector(std::move(expected));
  const lasc::Vector<Field> rhs = matrix * expected_vector;

  const auto gaussian = lasc::gaussian_elimination(matrix);
  for (std::size_t row = 0; row < n; ++row) {
    for (std::size_t col = 0; col < row; ++col) {
      if (!gaussian.first(row, col).is_zero()) {
        throw std::runtime_error("Gaussian elimination validation failed");
      }
    }
  }
  if (lasc::rank(matrix) != n ||
      lasc::determinant(matrix).is_zero()) {
    throw std::runtime_error("Dense matrix validation failed");
  }
  const auto reduced = lasc::rref(matrix);
  if (reduced.second.size() != n) {
    throw std::runtime_error("RREF validation failed");
  }
  for (std::size_t i = 0; i < n; ++i) {
    for (std::size_t j = 0; j < n; ++j) {
      const Field expected_value = i == j ? Field::one() : Field::zero();
      if (reduced.first(i, j) != expected_value) {
        throw std::runtime_error("RREF identity validation failed");
      }
    }
  }
  if (matrix * lasc::matrix_inverse(matrix) !=
      lasc::Matrix<Field>(
          [&] {
            std::vector<std::vector<Field>> identity(
                n, std::vector<Field>(n, Field::zero()));
            for (std::size_t i = 0; i < n; ++i) {
              identity[i][i] = Field::one();
            }
            return identity;
          }()) ||
      lasc::solve(matrix, rhs) != expected_vector) {
    throw std::runtime_error("Inverse or solve validation failed");
  }
  return {matrix, rhs};
}

const Workload& workload_for(std::size_t n) {
  static const std::vector<Workload> workloads = [] {
    std::vector<Workload> result;
    for (const std::size_t size : {50U, 100U, 150U, 200U}) {
      result.push_back(make_workload(size));
    }
    return result;
  }();
  return workloads.at(n / 50U - 1U);
}

void benchmark_determinant(benchmark::State& state) {
  const auto& matrix = workload_for(static_cast<std::size_t>(state.range(0))).matrix;
  for (auto _ : state) {
    benchmark::DoNotOptimize(lasc::determinant(matrix));
  }
}

void benchmark_gaussian_elimination(benchmark::State& state) {
  const auto& matrix = workload_for(static_cast<std::size_t>(state.range(0))).matrix;
  for (auto _ : state) {
    benchmark::DoNotOptimize(lasc::gaussian_elimination(matrix));
  }
}

void benchmark_rref(benchmark::State& state) {
  const auto& matrix = workload_for(static_cast<std::size_t>(state.range(0))).matrix;
  for (auto _ : state) {
    benchmark::DoNotOptimize(lasc::rref(matrix));
  }
}

void benchmark_inverse(benchmark::State& state) {
  const auto& matrix = workload_for(static_cast<std::size_t>(state.range(0))).matrix;
  for (auto _ : state) {
    benchmark::DoNotOptimize(lasc::matrix_inverse(matrix));
  }
}

void benchmark_rank(benchmark::State& state) {
  const auto& matrix = workload_for(static_cast<std::size_t>(state.range(0))).matrix;
  for (auto _ : state) {
    benchmark::DoNotOptimize(lasc::rank(matrix));
  }
}

void benchmark_solve(benchmark::State& state) {
  const auto size = static_cast<std::size_t>(state.range(0));
  const auto& workload = workload_for(size);
  for (auto _ : state) {
    benchmark::DoNotOptimize(lasc::solve(workload.matrix, workload.rhs));
  }
}

void configure_benchmark(benchmark::internal::Benchmark* benchmark) {
  benchmark->Arg(50)->Arg(100)->Arg(150)->Arg(200)->Repetitions(10);
}

}  // namespace

BENCHMARK(benchmark_determinant)->Apply(configure_benchmark);
BENCHMARK(benchmark_gaussian_elimination)->Apply(configure_benchmark);
BENCHMARK(benchmark_rref)->Apply(configure_benchmark);
BENCHMARK(benchmark_inverse)->Apply(configure_benchmark);
BENCHMARK(benchmark_rank)->Apply(configure_benchmark);
BENCHMARK(benchmark_solve)->Apply(configure_benchmark);

BENCHMARK_MAIN();

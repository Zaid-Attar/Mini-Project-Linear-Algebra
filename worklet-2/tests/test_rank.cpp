#include <sstream>
#include <string>
#include <vector>

#include "lasc/rank.hpp"
#include "test_cli.hpp"

using F7 = lasc::FieldElement<7>;
using F2 = lasc::FieldElement<2>;

template <typename T>
std::string matrix_input(const std::string& name, const lasc::Matrix<T>& matrix) {
  std::ostringstream out;
  out << name << " (" << matrix.rows() << 'x' << matrix.cols() << "):\n"
      << matrix;
  return out.str();
}

int main() {
  using test_cli::TestCase;
  std::vector<TestCase> cases;

  cases.push_back({"Identity matrix", [] {
    lasc::Matrix<F7> matrix({{F7(1), F7(0), F7(0)},
                             {F7(0), F7(1), F7(0)},
                             {F7(0), F7(0), F7(1)}});
    const std::size_t actual = lasc::rank(matrix);
    return test_cli::report("Identity matrix rank", matrix_input("A", matrix),
                            3U, actual, actual == 3);
  }});

  cases.push_back({"Zero and single-element matrices", [] {
    lasc::Matrix<F7> zero({{F7(0), F7(0), F7(0)},
                           {F7(0), F7(0), F7(0)}});
    lasc::Matrix<F7> one({{F7(5)}});
    const std::size_t zero_rank = lasc::rank(zero);
    const std::size_t one_rank = lasc::rank(one);
    const bool passed = zero_rank == 0 && one_rank == 1;
    std::ostringstream input;
    input << matrix_input("Zero matrix", zero) << matrix_input("1x1 matrix", one);
    std::ostringstream actual;
    actual << "rank(zero)=" << zero_rank << ", rank(1x1)=" << one_rank;
    return test_cli::report("Zero and 1x1 edge cases", input.str(),
                            "rank(zero)=0, rank(1x1)=1", actual.str(), passed);
  }});

  cases.push_back({"Wide and tall matrices", [] {
    lasc::Matrix<F7> wide({{F7(1), F7(0), F7(2), F7(3)},
                           {F7(0), F7(1), F7(4), F7(5)}});
    lasc::Matrix<F7> tall({{F7(1), F7(0)},
                           {F7(0), F7(1)},
                           {F7(1), F7(1)},
                           {F7(2), F7(3)}});
    const std::size_t wide_rank = lasc::rank(wide);
    const std::size_t tall_rank = lasc::rank(tall);
    std::ostringstream input;
    input << matrix_input("Wide matrix", wide) << matrix_input("Tall matrix", tall);
    std::ostringstream actual;
    actual << "rank(wide)=" << wide_rank << ", rank(tall)=" << tall_rank;
    const bool passed = wide_rank == 2 && tall_rank == 2;
    return test_cli::report("Rectangular matrix shapes", input.str(),
                            "rank(wide)=2, rank(tall)=2", actual.str(), passed);
  }});

  cases.push_back({"Dependent rows", [] {
    lasc::Matrix<F7> matrix({{F7(1), F7(2), F7(3)},
                             {F7(2), F7(4), F7(6)},
                             {F7(1), F7(0), F7(1)}});
    const std::size_t actual = lasc::rank(matrix);
    return test_cli::report("Linearly dependent rows", matrix_input("A", matrix),
                            2U, actual, actual == 2);
  }});

  cases.push_back({"Pivot row swap and zero columns", [] {
    lasc::Matrix<F7> matrix({{F7(0), F7(0), F7(1)},
                             {F7(0), F7(1), F7(2)},
                             {F7(0), F7(2), F7(4)}});
    const std::size_t actual = lasc::rank(matrix);
    return test_cli::report("Skipped zero columns and pivot search", matrix_input("A", matrix),
                            2U, actual, actual == 2);
  }});

  cases.push_back({"Input matrix remains unchanged", [] {
    lasc::Matrix<F7> matrix({{F7(0), F7(1)}, {F7(1), F7(0)}});
    const lasc::Matrix<F7> original = matrix;
    const std::size_t actual_rank = lasc::rank(matrix);
    const bool unchanged = matrix == original;
    std::ostringstream actual;
    actual << "rank=" << actual_rank << "; matrix after rank():\n" << matrix;
    return test_cli::report("rank() preserves its input", matrix_input("Original A", original),
                            "rank=2; matrix is unchanged", actual.str(),
                            actual_rank == 2 && unchanged);
  }});

  cases.push_back({"Finite-field-dependent rank", [] {
    lasc::Matrix<F7> over_f7({{F7(1), F7(1)}, {F7(1), F7(-1)}});
    lasc::Matrix<F2> over_f2({{F2(1), F2(1)}, {F2(1), F2(-1)}});
    const std::size_t rank_f7 = lasc::rank(over_f7);
    const std::size_t rank_f2 = lasc::rank(over_f2);
    std::ostringstream input;
    input << matrix_input("A over F_7", over_f7) << matrix_input("A over F_2", over_f2);
    std::ostringstream actual;
    actual << "rank over F_7=" << rank_f7 << ", rank over F_2=" << rank_f2;
    const bool passed = rank_f7 == 2 && rank_f2 == 1;
    return test_cli::report("Rank depends on the field", input.str(),
                            "rank over F_7=2, rank over F_2=1", actual.str(), passed);
  }});

  cases.push_back({"Transpose rank property", [] {
    lasc::Matrix<F7> matrix({{F7(1), F7(2), F7(3), F7(4)},
                             {F7(2), F7(4), F7(6), F7(1)},
                             {F7(0), F7(1), F7(0), F7(1)}});
    const std::size_t rank = lasc::rank(matrix);
    const std::size_t transpose_rank = lasc::rank(matrix.transpose());
    std::ostringstream input;
    input << matrix_input("A", matrix) << matrix_input("A^T", matrix.transpose());
    std::ostringstream actual;
    actual << "rank(A)=" << rank << ", rank(A^T)=" << transpose_rank;
    const bool passed = rank == 2 && rank == transpose_rank;
    return test_cli::report("rank(A) = rank(A^T)", input.str(),
                            "both ranks equal 2", actual.str(), passed);
  }});

  return test_cli::run_menu("Worklet 2 — Matrix Rank Test Console", cases);
}
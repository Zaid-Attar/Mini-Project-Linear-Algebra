#include <cassert>
#include <iostream>
#include <vector>
<<<<<<< HEAD
#include <lasc/rank.hpp>
=======
#include <rank.hpp>
>>>>>>> Pratik

using F7 = lasc::FieldElement<7>;
using F2 = lasc::FieldElement<2>;
using Grid = std::vector<std::vector<F7>>;

<<<<<<< HEAD
// Basic shapes => identity, zero matrix, wide & tall matrices
void test_basic_shapes() {
  // Identity 3x3 -> rank 3
=======
// Basic shapes => identity, zero matrix, wide and tall matrices
void test_basic_shapes() {
  // Identity 3x3 => rank 3
>>>>>>> Pratik
  Grid id = {{F7(1), F7(0), F7(0)},
             {F7(0), F7(1), F7(0)},
             {F7(0), F7(0), F7(1)}};
  assert(lasc::rank(lasc::Matrix<F7>(id)) == 3);

  // Zero matrix 2x3 => rank 0
  lasc::Matrix<F7> zero(2, 3);
  assert(lasc::rank(zero) == 0);

<<<<<<< HEAD
  // Wide 2x4 =>  rank 2 (cannot be more than number of rows)
=======
  // Wide 2x4 => rank 2 (cannot be more than number of rows)
>>>>>>> Pratik
  Grid wide = {{F7(1), F7(0), F7(2), F7(3)},
               {F7(0), F7(1), F7(4), F7(5)}};
  assert(lasc::rank(lasc::Matrix<F7>(wide)) == 2);

  // Tall 4x2 => rank 2 (cannot be more than number of columns)
  Grid tall = {{F7(1), F7(0)},
               {F7(0), F7(1)},
               {F7(1), F7(1)},
               {F7(2), F7(3)}};
  assert(lasc::rank(lasc::Matrix<F7>(tall)) == 2);
}

// Rows that are copies or multiples of other rows
void test_dependent_rows() {
  // Row 2 = 2 * Row 1 => rank 1
  Grid multiple = {{F7(1), F7(2)},
                   {F7(2), F7(4)}};
  assert(lasc::rank(lasc::Matrix<F7>(multiple)) == 1);

  // All three rows identical => rank 1
  Grid same = {{F7(3), F7(4), F7(5)},
               {F7(3), F7(4), F7(5)},
               {F7(3), F7(4), F7(5)}};
  assert(lasc::rank(lasc::Matrix<F7>(same)) == 1);

  // Classic [[1,2,3],[4,5,6],[7,8,9]] => rank 2
  Grid classic = {{F7(1), F7(2), F7(3)},
                  {F7(4), F7(5), F7(6)},
                  {F7(7), F7(8), F7(9)}};
  assert(lasc::rank(lasc::Matrix<F7>(classic)) == 2);

  // Independent rows [[1,2,3],[4,5,6]] => rank 2
  Grid independent = {{F7(1), F7(2), F7(3)},
                      {F7(4), F7(5), F7(6)}};
  assert(lasc::rank(lasc::Matrix<F7>(independent)) == 2);
}

// Cases where the algorithm must swap rows or skip a column
void test_swaps_and_zero_columns() {
  // First column starts with 0, so a swap is needed
  Grid swap = {{F7(0), F7(1)},
               {F7(1), F7(0)}};
  lasc::Matrix<F7> s(swap);
  assert(lasc::rank(s) == 2);

  // Input matrix must not be changed by rank()
  assert(s(0, 0).value() == 0);
  assert(s(1, 0).value() == 1);

  // Zero row in the middle
  Grid gap = {{F7(1), F7(2)},
              {F7(0), F7(0)},
              {F7(0), F7(3)}};
  assert(lasc::rank(lasc::Matrix<F7>(gap)) == 2);

  // A whole column of zeros: pivot is skipped, rank still 1
  Grid zero_col = {{F7(0), F7(1)},
                   {F7(0), F7(2)}};
  assert(lasc::rank(lasc::Matrix<F7>(zero_col)) == 1);
}

// Field-specific behaviour and the rank(A) == rank(A^T) property
void test_field_and_transpose() {
  // [[1,1],[1,-1]]: rank 2 over F_7, but rank 1 over F_2 (because -1 = 1)
  Grid g7 = {{F7(1), F7(1)}, {F7(1), F7(-1)}};
  std::vector<std::vector<F2>> g2 = {{F2(1), F2(1)}, {F2(1), F2(-1)}};
  assert(lasc::rank(lasc::Matrix<F7>(g7)) == 2);
  assert(lasc::rank(lasc::Matrix<F2>(g2)) == 1);

  // rank(A) == rank(A^T) on a 3x4 matrix (row 2 = 2 * row 1 mod 7, so rank 2)
  Grid a = {{F7(1), F7(2), F7(3), F7(4)},
            {F7(2), F7(4), F7(6), F7(1)},
            {F7(0), F7(1), F7(0), F7(1)}};
  lasc::Matrix<F7> m(a);
  assert(lasc::rank(m) == 2);
  assert(lasc::rank(m) == lasc::rank(m.transpose()));
}

int main() {
  std::cout << "Running Rank tests...\n";

  test_basic_shapes();
<<<<<<< HEAD
  std::cout << "  [PASS] Identity, zero, large matrices\n";
=======
  std::cout << "  [PASS] Identity, zero, wide and tall matrices\n";
>>>>>>> Pratik

  test_dependent_rows();
  std::cout << "  [PASS] Dependent and independent rows\n";

  test_swaps_and_zero_columns();
  std::cout << "  [PASS] Row swaps, zero rows/columns, input unchanged\n";

  test_field_and_transpose();
  std::cout << "  [PASS] Field dependence (F_2 vs F_7) and rank(A) = rank(A^T)\n";

  std::cout << "All Rank tests passed successfully!\n";
  return 0;
}
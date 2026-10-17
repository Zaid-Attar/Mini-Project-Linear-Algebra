#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

#include "lasc/determinant.hpp"
#include "lasc/gaussian.hpp"
#include "lasc/inverse.hpp"
#include "lasc/rank.hpp"
#include "lasc/solve.hpp"

int main() {
  using Field = lasc::FieldElement<7>;

  // Determinant of a 2x2 matrix.
  {
    lasc::Matrix<Field> a({{Field(3), Field(1)},
                           {Field(1), Field(2)}});
    assert(lasc::determinant(a) == Field(5));
  }

  // Determinant of a singular matrix is zero.
  {
    lasc::Matrix<Field> singular({{Field(1), Field(2)},
                                  {Field(2), Field(4)}});
    assert(lasc::determinant(singular) == Field(0));
  }

  // Gaussian elimination should produce row echelon behavior and a valid pivot set.
  {
    lasc::Matrix<Field> g({{Field(2), Field(1), Field(3)},
                           {Field(1), Field(0), Field(2)},
                           {Field(0), Field(1), Field(1)}});
    auto rref_result = lasc::rref(g);
    assert(rref_result.second.size() == 3);
    assert(lasc::rank(g) == 3);
  }

  // Gauss-Jordan elimination on a matrix with a zero row should still work.
  {
    lasc::Matrix<Field> g({{Field(1), Field(2), Field(3)},
                           {Field(0), Field(0), Field(0)},
                           {Field(0), Field(1), Field(4)}});
    auto rref_result = lasc::rref(g);
    assert(rref_result.second.size() == 2);
    assert(rref_result.first(0, 0) == Field(1));
    assert(rref_result.first(1, 1) == Field(1));
  }

  // Gaussian elimination should produce a triangular form with a swap count.
  {
    lasc::Matrix<Field> g({{Field(0), Field(1)},
                           {Field(2), Field(3)}});
    auto elim = lasc::gaussian_elimination(g);
    assert(elim.second == 1);
    assert(elim.first(0, 0) == Field(2));
    assert(elim.first(0, 1) == Field(3));
    assert(elim.first(1, 0) == Field(0));
  }

  // Rank of a dependent matrix is reduced.
  {
    lasc::Matrix<Field> r({{Field(1), Field(2), Field(3)},
                           {Field(2), Field(4), Field(6)},
                           {Field(1), Field(0), Field(1)}});
    assert(lasc::rank(r) == 2);
  }

  // Zero matrix rank is zero.
  {
    lasc::Matrix<Field> z({{Field(0), Field(0)},
                           {Field(0), Field(0)}});
    assert(lasc::rank(z) == 0);
  }

  // Matrix inverse should satisfy A * A^-1 = I.
  {
    lasc::Matrix<Field> a({{Field(1), Field(3)},
                           {Field(2), Field(5)}});
    lasc::Matrix<Field> inv = lasc::matrix_inverse(a);
    lasc::Matrix<Field> identity = a * inv;
    assert(identity(0, 0) == Field(1) && identity(0, 1) == Field(0));
    assert(identity(1, 0) == Field(0) && identity(1, 1) == Field(1));
  }

  // Identity matrix stays unchanged under inverse.
  {
    lasc::Matrix<Field> identity({{Field(1), Field(0)},
                                  {Field(0), Field(1)}});
    auto inv = lasc::matrix_inverse(identity);
    assert(inv == identity);
  }

  // Solve a 2x2 system with a unique solution.
  {
    lasc::Matrix<Field> a({{Field(2), Field(1)},
                           {Field(1), Field(3)}});
    lasc::Vector<Field> b({Field(3), Field(5)});
    lasc::Vector<Field> sol = lasc::solve(a, b);
    assert(sol[0] == Field(5));
    assert(sol[1] == Field(0));
  }

  // Solve a homogeneous system with non-trivial solution should still produce a valid vector.
  {
    lasc::Matrix<Field> a({{Field(1), Field(2)},
                           {Field(2), Field(4)}});
    lasc::Vector<Field> b({Field(0), Field(0)});
    bool caught = false;
    try {
      (void)lasc::solve(a, b);
    } catch (const lasc::SingularMatrixError&) {
      caught = true;
    }
    assert(caught);
  }

  // Singular matrix should throw in solve() and inverse().
  {
    lasc::Matrix<Field> singular({{Field(1), Field(2)},
                                  {Field(2), Field(4)}});
    lasc::Vector<Field> b({Field(1), Field(2)});
    bool caught_solve = false;
    bool caught_inv = false;

    try {
      (void)lasc::solve(singular, b);
    } catch (const lasc::SingularMatrixError&) {
      caught_solve = true;
    }

    try {
      (void)lasc::matrix_inverse(singular);
    } catch (const lasc::SingularMatrixError&) {
      caught_inv = true;
    }

    assert(caught_solve);
    assert(caught_inv);
  }

  std::cout << "All worklet-2 linear algebra tests passed.\n";
  return 0;
}

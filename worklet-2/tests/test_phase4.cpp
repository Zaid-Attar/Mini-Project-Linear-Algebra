#include <gtest/gtest.h>

#include <vector>

#include "lasc/determinant.hpp"
#include "lasc/gaussian.hpp"
#include "lasc/inverse.hpp"
#include "lasc/rank.hpp"
#include "lasc/solve.hpp"

using Field = lasc::FieldElement<7>;

namespace {

lasc::Matrix<Field> sample_matrix() {
  return lasc::Matrix<Field>(
      {{Field(1), Field(3)}, {Field(2), Field(5)}});
}

TEST(Rank, HandlesZeroRectangularAndDependentMatrices) {
  EXPECT_EQ(lasc::rank(lasc::Matrix<Field>(
                {{Field(0), Field(0), Field(0)},
                 {Field(0), Field(0), Field(0)}})),
            0U);
  EXPECT_EQ(lasc::rank(lasc::Matrix<Field>(
                {{Field(1), Field(0), Field(2), Field(3)},
                 {Field(0), Field(1), Field(4), Field(5)}})),
            2U);
  EXPECT_EQ(lasc::rank(lasc::Matrix<Field>(
                {{Field(1), Field(2), Field(3)},
                 {Field(2), Field(4), Field(6)},
                 {Field(1), Field(0), Field(1)}})),
            2U);
}

TEST(Rank, PreservesInputAndFindsPivotsAfterZeroColumns) {
  const lasc::Matrix<Field> matrix(
      {{Field(0), Field(0), Field(1)},
       {Field(0), Field(1), Field(2)},
       {Field(0), Field(2), Field(4)}});
  const auto original = matrix;
  EXPECT_EQ(lasc::rank(matrix), 2U);
  EXPECT_EQ(matrix, original);
}

TEST(Determinant, ComputesValuesAndRejectsNonSquareInput) {
  EXPECT_EQ(lasc::determinant(lasc::Matrix<Field>(
                {{Field(3), Field(1)}, {Field(1), Field(2)}})),
            Field(5));
  EXPECT_EQ(lasc::determinant(lasc::Matrix<Field>(
                {{Field(0), Field(1)}, {Field(2), Field(3)}})),
            Field(5));
  EXPECT_EQ(lasc::determinant(lasc::Matrix<Field>(
                {{Field(1), Field(2)}, {Field(2), Field(4)}})),
            Field(0));
  EXPECT_EQ(lasc::determinant(lasc::Matrix<Field>({{Field(4)}})), Field(4));
  EXPECT_THROW(
      lasc::determinant(lasc::Matrix<Field>(
          {{Field(1), Field(2), Field(3)}, {Field(4), Field(5), Field(6)}})),
      lasc::MatrixDimensionError);
}

TEST(GaussianElimination, ProducesUpperTriangularFormAndCountsSwaps) {
  const auto result = lasc::gaussian_elimination(lasc::Matrix<Field>(
      {{Field(0), Field(1)}, {Field(2), Field(3)}}));
  EXPECT_EQ(result.second, 1);
  EXPECT_EQ(result.first(0, 0), Field(2));
  EXPECT_EQ(result.first(0, 1), Field(3));
  EXPECT_EQ(result.first(1, 0), Field(0));
}

TEST(GaussianElimination, RrefReportsPivotColumnsForZeroInput) {
  const auto result = lasc::rref(
      lasc::Matrix<Field>({{Field(0), Field(0)}, {Field(0), Field(0)}}));
  EXPECT_EQ(result.first,
            lasc::Matrix<Field>({{Field(0), Field(0)}, {Field(0), Field(0)}}));
  EXPECT_TRUE(result.second.empty());
}

TEST(Inverse, HandlesIdentityOneByOneAndVerifiesProduct) {
  const lasc::Matrix<Field> identity(
      {{Field(1), Field(0)}, {Field(0), Field(1)}});
  EXPECT_EQ(lasc::matrix_inverse(identity), identity);
  EXPECT_EQ(lasc::matrix_inverse(lasc::Matrix<Field>({{Field(4)}}))(0, 0),
            Field(2));
  const auto matrix = sample_matrix();
  EXPECT_EQ(matrix * lasc::matrix_inverse(matrix), identity);
}

TEST(Inverse, RejectsSingularAndNonSquareInput) {
  EXPECT_THROW(lasc::matrix_inverse(lasc::Matrix<Field>(
                   {{Field(1), Field(2)}, {Field(2), Field(4)}})),
               lasc::SingularMatrixError);
  EXPECT_THROW(lasc::matrix_inverse(lasc::Matrix<Field>(
                   {{Field(1), Field(2), Field(3)},
                    {Field(4), Field(5), Field(6)}})),
               lasc::MatrixDimensionError);
}

TEST(Solve, SolvesUniqueSystemsIncludingPivotSwap) {
  EXPECT_EQ(lasc::solve(
                lasc::Matrix<Field>({{Field(2), Field(1)},
                                     {Field(1), Field(3)}}),
                lasc::Vector<Field>({Field(3), Field(5)})),
            lasc::Vector<Field>({Field(5), Field(0)}));
  EXPECT_EQ(lasc::solve(
                lasc::Matrix<Field>({{Field(0), Field(1)},
                                     {Field(2), Field(3)}}),
                lasc::Vector<Field>({Field(3), Field(4)})),
            lasc::Vector<Field>({Field(1), Field(3)}));
}

TEST(Solve, RejectsSingularNonSquareAndMismatchedSystems) {
  EXPECT_THROW(lasc::solve(
                   lasc::Matrix<Field>({{Field(1), Field(2)},
                                        {Field(2), Field(4)}}),
                   lasc::Vector<Field>({Field(1), Field(2)})),
               lasc::SingularMatrixError);
  EXPECT_THROW(lasc::solve(
                   lasc::Matrix<Field>({{Field(1), Field(2), Field(3)},
                                        {Field(4), Field(5), Field(6)}}),
                   lasc::Vector<Field>({Field(1), Field(2)})),
               lasc::MatrixDimensionError);
  EXPECT_THROW(lasc::solve(
                   lasc::Matrix<Field>({{Field(1), Field(0)},
                                        {Field(0), Field(1)}}),
                   lasc::Vector<Field>({Field(1)})),
               lasc::VectorDimensionError);
}

TEST(Integration, RankDeterminantInverseAndSolveAgree) {
  const auto matrix = sample_matrix();
  const lasc::Vector<Field> rhs({Field(4), Field(2)});
  const auto solution = lasc::solve(matrix, rhs);
  EXPECT_EQ(matrix * solution, rhs);
  EXPECT_EQ(matrix * lasc::matrix_inverse(matrix),
            lasc::Matrix<Field>({{Field(1), Field(0)},
                                 {Field(0), Field(1)}}));
  EXPECT_EQ(lasc::rank(matrix), 2U);
  EXPECT_NE(lasc::determinant(matrix), Field(0));
}

}  // namespace

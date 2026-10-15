#include "test_framework.hpp"
#include "../include/lasc/field_element.hpp"
#include "../include/lasc/matrix.hpp"

using Field = lasc::FieldElement<7>;
using MatrixF = lasc::Matrix<Field>;

// 1. Test Matrix Constructors and Dimensions
TEST_CASE(MatrixCore, DefaultAndParameterizedConstructors) {
    MatrixF m_empty;
    ASSERT_EQUALS(m_empty.rows(), 0);
    ASSERT_EQUALS(m_empty.cols(), 0);

    MatrixF m_zero(4, 5);
    ASSERT_EQUALS(m_zero.rows(), 4);
    ASSERT_EQUALS(m_zero.cols(), 5);
    ASSERT_TRUE(m_zero(0, 0).is_zero());
}

// 2. Test Matrix Transpose Identity: (A^T)^T == A
TEST_CASE(MatrixAlgebra, TransposeIdentity) {
    MatrixF A = {{{Field(1), Field(2)}, 
                  {Field(3), Field(4)}}};

    MatrixF A_transpose = A.transpose();
    MatrixF A_double_transpose = A_transpose.transpose();

    ASSERT_TRUE(A == A_double_transpose);
}

// 3. Test Dimension Mismatch Error Handling
TEST_CASE(MatrixErrors, AdditionDimensionMismatch) {
    MatrixF A(2, 2);
    MatrixF B(3, 3);

    // Verifies that adding incompatible sizes correctly triggers your exception
    ASSERT_THROWS(A + B, lasc::MatrixDimensionError);
}

// 4. Test Standard Matrix Multiplication O(n^3)
TEST_CASE(MatrixAlgebra, StandardMultiplication) {
    // Identity Matrix multiplication test: A * I = A
    MatrixF A = {{{Field(3), Field(5)}, 
                  {Field(1), Field(4)}}};
                  
    MatrixF I = {{{Field(1), Field(0)}, 
                  {Field(0), Field(1)}}};

    MatrixF result = A * I;
    ASSERT_TRUE(result == A);
}

TEST_CASE(MatrixAlgebra, StandardSubtraction) {
    MatrixF A = {{{Field(3), Field(5)}, 
                  {Field(1), Field(4)}}};
                  
    MatrixF B = {{{Field(1), Field(0)}, 
                  {Field(0), Field(1)}}};

    MatrixF C = {{{Field(2), Field(5)}, 
                  {Field(1), Field(3)}}};

    ASSERT_TRUE(C == A - B);
}

int main() {
    return lasc::test::TestRegistry::instance().run_all();
}
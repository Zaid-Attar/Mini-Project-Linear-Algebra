#ifndef LASC_UTILITY_HPP_
#define LASC_UTILITY_HPP_

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

#include "lasc/matrix.hpp"

namespace lasc
{
#ifndef LASC_SINGULAR_MATRIX_ERROR_DEFINED_
#define LASC_SINGULAR_MATRIX_ERROR_DEFINED_
    class SingularMatrixError : public std::runtime_error
    {
    public:
        explicit SingularMatrixError(const std::string &msg = "Matrix is singular")
            : std::runtime_error(msg) {}
    };
#endif

    namespace detail
    {
        using SingularMatrixError = lasc::SingularMatrixError;


        template <typename T>
        std::vector<std::vector<T>> to_grid(const Matrix<T> &A)
        {
            std::vector<std::vector<T>> grid(A.rows(), std::vector<T>(A.cols()));
            for (std::size_t r = 0; r < A.rows(); ++r)
            {
                for (std::size_t c = 0; c < A.cols(); ++c)
                {
                    grid[r][c] = A(r, c);
                }
            }
            return grid;
        }

        inline bool pivots_are_full(const std::vector<std::size_t> &pivot_cols, std::size_t n)
        {
            if (pivot_cols.size() < n)
                return false;
            for (std::size_t i = 0; i < n; ++i)
            {
                if (pivot_cols[i] != i)
                    return false;
            }
            return true;
        }

    }
}

#endif

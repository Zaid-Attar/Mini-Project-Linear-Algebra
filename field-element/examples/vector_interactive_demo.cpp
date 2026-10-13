#include <iostream>
#include <vector>
#include <string>
#include <lasc/field_element.hpp>
#include <lasc/matrix.hpp>
#include <lasc/vector.hpp>

template <std::uint64_t P>
void run_interactive_session() {
  using F = lasc::FieldElement<P>;
  std::cout << "\n=======================================================\n";
  std::cout << "  Interactive Vector Playground over Finite Field F_" << P << "\n";
  std::cout << "=======================================================\n";

  size_t n = 0;
  std::cout << "Enter vector dimension N: ";
  if (!(std::cin >> n) || n == 0) {
    std::cout << "Invalid dimension.\n";
    return;
  }

  std::vector<F> raw_a;
  std::cout << "Enter " << n << " integers for Vector A (separated by space): ";
  for (size_t i = 0; i < n; ++i) {
    long long val;
    std::cin >> val;
    raw_a.push_back(F(val));
  }
  lasc::Vector<F> vecA(raw_a);

  std::vector<F> raw_b;
  std::cout << "Enter " << n << " integers for Vector B (separated by space): ";
  for (size_t i = 0; i < n; ++i) {
    long long val;
    std::cin >> val;
    raw_b.push_back(F(val));
  }
  lasc::Vector<F> vecB(raw_b);

  long long scalar_val = 1;
  std::cout << "Enter an integer scalar s to scale Vector A: ";
  std::cin >> scalar_val;
  F scalar(scalar_val);

  std::cout << "\n------------------- COMPUTED RESULTS -------------------\n";
  std::cout << "Vector A (canonical mod " << P << "): " << vecA << "\n";
  std::cout << "Vector B (canonical mod " << P << "): " << vecB << "\n";
  std::cout << "Scalar s:                        " << scalar << "\n\n";

  // Vector addition
  lasc::Vector<F> vecSum = vecA + vecB;
  std::cout << "1. Addition (A + B):             " << vecSum << "\n";

  // Vector subtraction
  lasc::Vector<F> vecDiff = vecA - vecB;
  std::cout << "2. Subtraction (A - B):          " << vecDiff << "\n";

  // Scalar multiplication
  lasc::Vector<F> vecScaled = vecA * scalar;
  std::cout << "3. Scalar Multiplication (s * A):" << vecScaled << "\n";

  // Dot product
  F dot_prod = vecA.dot(vecB);
  std::cout << "4. Dot Product (A · B):          " << dot_prod << " (mod " << P << ")\n";

  // Show breakdown of dot product
  std::cout << "   Step-by-step breakdown:       ";
  for (size_t i = 0; i < n; ++i) {
    std::cout << "(" << vecA[i] << " * " << vecB[i] << ")";
    if (i + 1 < n) std::cout << " + ";
  }
  std::cout << " = " << dot_prod << " mod " << P << "\n\n";

  // Matrix-Vector Multiplication demo
  std::cout << "5. Matrix-Vector Multiplication demo:\n";
  std::cout << "   Constructing a 2 x " << n << " Matrix M:\n";
  std::vector<std::vector<F>> mat_grid(2, std::vector<F>(n));
  for (size_t j = 0; j < n; ++j) {
    mat_grid[0][j] = F(j + 1);      // Row 0: 1, 2, 3...
    mat_grid[1][j] = F((j + 1) * 2);  // Row 1: 2, 4, 6...
  }
  lasc::Matrix<F> matM(mat_grid);
  std::cout << matM;

  lasc::Vector<F> matVecRes = matM * vecA;
  std::cout << "   Result of M * A: " << matVecRes << "\n";
  std::cout << "=======================================================\n\n";
}

int main() {
  std::cout << "=======================================================\n";
  std::cout << "    LASC Linear Algebra Library - Interactive Test    \n";
  std::cout << "=======================================================\n";
  std::cout << "Select Finite Field Prime Modulus:\n";
  std::cout << "  1) Prime P = 31 (from project Todo.md)\n";
  std::cout << "  2) Prime P = 7  (standard test prime)\n";
  std::cout << "  3) Prime P = 101 (larger 3-digit prime)\n";
  std::cout << "Choice (1-3, default 1): ";

  int choice = 1;
  if (!(std::cin >> choice)) {
    choice = 1;
  }

  if (choice == 2) {
    run_interactive_session<7>();
  } else if (choice == 3) {
    run_interactive_session<101>();
  } else {
    run_interactive_session<31>();
  }

  return 0;
}

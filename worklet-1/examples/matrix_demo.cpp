#include <iostream>
#include <vector>
#include "demo_common.hpp"
#include "../include/lasc/field_element.hpp"
#include "../include/lasc/matrix.hpp"
#include "../include/lasc/vector.hpp"

using namespace std;

int main(int argc, char** argv) {
  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "--help" || arg == "-h") {
      std::cout << "Usage: ./matrix_demo\n";
      return 0;
    }
  }

  cout << "Matrix Demo.\n\n";
  using field = lasc::FieldElement<7>;
  using matrix = lasc::Matrix<field>;

  matrix m; //empty matrix

  cout << "matrix m; dimensions " << m.rows() << "x" << m.cols() << "\n\n"; 
  
  matrix m2(16,16);

  cout << "matrix m2(16,16); dimensions " << m2.rows() << "x" << m2.cols() << "\n\n";

  vector<vector<field>> v = {
    {field(1), field(2)},
    {field(3), field(4)}
  };

  matrix m3(v);

  cout << "matrix m3(v); dimensions " << m3.rows() << "x" << m3.cols() << "\n\n";

  matrix m4(v);

  cout <<"Equality operator\n";
  cout << "m3 and m4 are two matrices of same values.\n";
  cout << "m3==m4: ";
  if (m3==m4)
    cout << "true\n\n";
  else
    cout << "false\n\n";
  
  
  cout <<"Inequality operator\n";
  cout << "m3 and m4 are two matrices of same values.\n";
  cout << "m3!=m4: ";
  if (m3!=m4)
    cout << "true\n\n";
  else
    cout << "false\n\n";


  cout << "Indexing can be done using m(i,j)\n";
  cout << "m3:\n";
  cout << m3;
  cout << "\n";


  cout << "Assignment can be done using m(i,j) = val\n";
  cout << "m4(0,0) = field(5); m4(0,1) = field(6); m4(1,0) = field(7); m4(1,1) = field(8);\n";
  m4(0,0) = field(5); m4(0,1) = field(6); m4(1,0) = field(7); m4(1,1) = field(8);  
  cout << "m4\n";
  cout << m4;
  cout << "\n";

  lasc::demo::section("Matrix Operations in F_7 and F_11");
  using F7 = lasc::FieldElement<7>;
  using F11 = lasc::FieldElement<11>;

  lasc::Matrix<F7> A7 = {{{F7(1), F7(2)}, {F7(3), F7(4)}}};
  lasc::Matrix<F7> B7 = {{{F7(5), F7(6)}, {F7(7), F7(8)}}};

  auto A7_plus_B7 = A7 + B7;
  auto A7_T = A7.transpose();
  auto A7_B7 = A7 * B7;
  auto B7_A7 = B7 * A7;

  lasc::demo::print_matrix("A (F_7)", A7);
  lasc::demo::print_matrix("B (F_7)", B7);
  lasc::demo::print_matrix("A + B (F_7)", A7_plus_B7);
  lasc::demo::print_matrix("A^T (F_7)", A7_T);
  lasc::demo::print_matrix("A * B (F_7)", A7_B7);
  lasc::demo::print_matrix("B * A (F_7)", B7_A7);

  lasc::demo::check("A * B in F_7 is [[5,1],[1,1]]", A7_B7(0,0).value() == 5 && A7_B7(0,1).value() == 1 && A7_B7(1,0).value() == 1 && A7_B7(1,1).value() == 1);
  lasc::demo::check("Non-commutative: A * B != B * A in F_7", A7_B7 != B7_A7);

  lasc::Matrix<F11> A11 = {{{F11(1), F11(2)}, {F11(3), F11(4)}}};
  lasc::Matrix<F11> B11 = {{{F11(5), F11(6)}, {F11(7), F11(8)}}};
  auto A11_B11 = A11 * B11;
  lasc::demo::print_matrix("A * B (F_11)", A11_B11);
  lasc::demo::check("A * B in F_11 is [[8,0],[10,6]]", A11_B11(0,0).value() == 8 && A11_B11(0,1).value() == 0 && A11_B11(1,0).value() == 10 && A11_B11(1,1).value() == 6);

  lasc::demo::section("Rectangular Matrix Multiplication (2x3 * 3x2 in F_7)");
  lasc::Matrix<F7> rect_A = {{{F7(1), F7(2), F7(3)}, {F7(4), F7(5), F7(6)}}};
  lasc::Matrix<F7> rect_B = {{{F7(7), F7(8)}, {F7(9), F7(10)}, {F7(11), F7(12)}}};
  auto rect_C = rect_A * rect_B;
  lasc::demo::print_matrix("rect_A (2x3)", rect_A);
  lasc::demo::print_matrix("rect_B (3x2)", rect_B);
  lasc::demo::print_matrix("rect_A * rect_B (2x2 in F_7)", rect_C);
  lasc::demo::check("rect_C == [[2, 1], [6, 0]]", rect_C(0,0).value() == 2 && rect_C(0,1).value() == 1 && rect_C(1,0).value() == 6 && rect_C(1,1).value() == 0);

  lasc::demo::section("Vector to Row/Column Matrix Conversions");
  lasc::Vector<F7> v_conv = {F7(1), F7(2), F7(3)};
  auto row_mat = v_conv.to_row_matrix();
  auto col_mat = v_conv.to_col_matrix();
  lasc::demo::print_matrix("v_conv.to_row_matrix()", row_mat);
  lasc::demo::print_matrix("v_conv.to_col_matrix()", col_mat);
  auto outer_prod = col_mat * row_mat;
  lasc::demo::print_matrix("col_mat * row_mat (Outer Product)", outer_prod);
  lasc::demo::check("row_mat dimensions 1x3", row_mat.rows() == 1 && row_mat.cols() == 3);
  lasc::demo::check("col_mat dimensions 3x1", col_mat.rows() == 3 && col_mat.cols() == 1);

  lasc::demo::section("Dimension Mismatch Error Catching");
  try {
    lasc::Matrix<F7> m_bad = rect_A * rect_A; // 2x3 * 2x3
    (void)m_bad;
    lasc::demo::check("Dimension mismatch should throw", false);
  } catch (const lasc::MatrixDimensionError& e) {
    cout << "  Caught expected MatrixDimensionError: " << e.what() << "\n";
    lasc::demo::check("Caught MatrixDimensionError on 2x3 * 2x3", true);
  }

  return lasc::demo::finish();
}
#include <iostream>
#include "../include/lasc/matrix.hpp"
#include "../include/lasc/field_element.hpp"

using namespace std;

int
main()
{
  cout << "Matrix Demo.\n";
  using field = lasc::FieldElement<7>;
  using matrix = lasc::Matrix<field>;

  matrix m; //empty matrix

  cout << "matrix m; dimensions " << m.rows() << "x" << m.cols() << "\n"; 
  
  matrix m2(16,16);

  cout << "matrix m(16,16); dimensions " << m2.rows() << "x" << m2.cols() << "\n";
}
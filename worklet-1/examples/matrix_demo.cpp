#include <iostream>
#include "../include/lasc/matrix.hpp"
#include "../include/lasc/field_element.hpp"
#include "../include/lasc/vector.hpp"
#include <vector>

using namespace std;

int
main()
{
  cout << "Matrix Demo.\n\n";
  using field = lasc::FieldElement<7>;
  using matrix = lasc::Matrix<field>;
  using vec = lasc::Vector<field>;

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

  vector<vector<field>> v1 = {
    {field(1), field(2)},
    {field(3), field(4)}
  };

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


  cout << "Addition operator, simply use m5 = m3 + m4;\n";
  matrix m5 = m3 + m4;
  cout << "m5\n";
  cout << m5;
  cout << "\n";

  cout << "Multiplication operator, matrix*matrix, simply use m6 = m3 * m4;\n";
  matrix m6 = m3 * m4;
  cout << "m6\n";
  cout << m6;
  cout << "\n";

  cout << "Multiplication operator, scalar*matrix, simply use k = 2; m7 = field(k) * m6;\n";
  matrix m7 = field(2) * m6;
  cout << "m7\n";
  cout << m7;
  cout << "\n";

  cout << "Transpose operator, simply use m8 = m5.transpose()\n";
  matrix m8 = m5.transpose();
  cout << "m8\n";
  cout << m8;
  cout << "\n";

  cout << "Printing a matrix, simply use cout << m8\n";
  cout << m8;
  cout << "\n";
}
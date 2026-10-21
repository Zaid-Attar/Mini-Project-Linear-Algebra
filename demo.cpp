#include <iostream>
#include "lasc.hpp"

using namespace std;
using namespace lasc;

int main() {
  using Field = FieldElement<97>;

  int x1, x2, y1, y2;
  cout << "Enter 2 numbers for Vector X (space-separated): ";
  cin >> x1 >> x2;
  cout << "Enter 2 numbers for Vector Y (space-separated): ";
  cin >> y1 >> y2;

  Vector<Field> X(2), Y(2);
  X[0] = Field(x1); X[1] = Field(x2);
  Y[0] = Field(y1); Y[1] = Field(y2);

  // 1. Split vectors into 3 additive secret shares
  auto x_shares = share(X, 3);
  auto y_shares = share(Y, 3);

  cout << "\nParty 0 holds share of X: [" << x_shares[0][0] << ", " << x_shares[0][1] << "]\n";
  cout << "Party 1 holds share of X: [" << x_shares[1][0] << ", " << x_shares[1][1] << "]\n";
  cout << "Party 2 holds share of X: [" << x_shares[2][0] << ", " << x_shares[2][1] << "]\n";

  cout << "\nParty 0 holds share of Y: [" << y_shares[0][0] << ", " << y_shares[0][1] << "]\n";
  cout << "Party 1 holds share of Y: [" << y_shares[1][0] << ", " << y_shares[1][1] << "]\n";
  cout << "Party 2 holds share of Y: [" << y_shares[2][0] << ", " << y_shares[2][1] << "]\n";
  // 2. Compute Private Inner Product directly on shares
  Field result = private_inner_product(x_shares, y_shares);

  // 3. Expected plaintext: (x1*y1 + x2*y2) mod 97
  Field expected = (X[0] * Y[0]) + (X[1] * Y[1]);

  cout << "\nSecure Inner Product <X, Y> mod 97 = " << result << '\n';
  cout << "Plaintext Expected Result          = " << expected << '\n';

  return 0;
}

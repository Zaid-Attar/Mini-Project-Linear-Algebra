#include <iostream>
#include <vector>
#include "lasc.hpp"

using namespace std;
using namespace lasc;

int main() {
  constexpr uint64_t P = 97;
  using Field = FieldElement<P>;

  int x1, x2, y1, y2;
  cout << "Enter 2 integers for Vector X (space-separated): ";
  cin >> x1 >> x2;

  cout << "Enter 2 integers for Vector Y (space-separated): ";
  cin >> y1 >> y2;

  Vector<Field> X(2), Y(2);
  X[0] = Field(x1); X[1] = Field(x2);
  Y[0] = Field(y1); Y[1] = Field(y2);

  const size_t num_parties = 3;
  auto x_shares = share(X, num_parties);
  auto y_shares = share(Y, num_parties);

  cout << "\nParty 0 share of X: [" << x_shares[0][0] << ", " << x_shares[0][1] << "]\n";
  cout << "Party 1 share of X: [" << x_shares[1][0] << ", " << x_shares[1][1] << "]\n";
  cout << "Party 2 share of X: [" << x_shares[2][0] << ", " << x_shares[2][1] << "]\n";

  Field secure_dot = private_inner_product(x_shares, y_shares);
  Field plain_dot  = (X[0] * Y[0]) + (X[1] * Y[1]);

  cout << "\nSecure Inner Product <X, Y> mod 97 = " << secure_dot << '\n';
  cout << "Plaintext Expected Result          = " << plain_dot << '\n';

  return 0;
}

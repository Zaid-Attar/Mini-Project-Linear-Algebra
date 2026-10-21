#include <iostream>
#include "lasc.hpp"

using namespace std;
using namespace lasc;

int main()
{
  using Field = FieldElement<97>;

  int x, y;
  cout << "Enter first number (Secret A): ";
  cin >> x;
  cout << "Enter second number (Secret B): ";
  cin >> y;

  Field a(x);
  Field b(y);

  // 1. Split into 3 additive secret shares
  auto a_shares = share(a, 3);
  auto b_shares = share(b, 3);

  cout << "\nParty 0 holds share of A: " << a_shares[0] << '\n';
  cout << "Party 1 holds share of A: " << a_shares[1] << '\n';
  cout << "Party 2 holds share of A: " << a_shares[2] << '\n';

  cout << "\nParty 0 holds share of B: " << b_shares[0] << '\n';
  cout << "Party 1 holds share of B: " << b_shares[1] << '\n';
  cout << "Party 2 holds share of B: " << b_shares[2] << '\n';

  // 2. Add them securely on the shares (0 communication rounds)
  auto sum_shares = secure_add(a_shares, b_shares);

  // 3. Reconstruct only the final sum
  Field result = reconstruct(sum_shares);

  cout << "\nSecret sum (" << a << " + " << b << ") mod 97 = " << result << '\n';
  cout << "Plaintext Expected Result          = " << (a + b) << '\n';

  return 0;
}

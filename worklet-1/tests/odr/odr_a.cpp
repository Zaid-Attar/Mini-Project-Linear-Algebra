#include "../../include/lasc/field_element.hpp"
#include "../../include/lasc/matrix.hpp"
#include "../../include/lasc/vector.hpp"

// Forward declaration from odr_b.cpp
void run_odr_b();

void run_odr_a() {
  using F7 = lasc::FieldElement<7>;
  lasc::Vector<F7> v = {F7(1), F7(2)};
  lasc::Matrix<F7> m(2, 2);
  auto res = m * v;
  (void)res;
}

int main() {
  run_odr_a();
  run_odr_b();
  return 0;
}

#include "../../include/lasc/field_element.hpp"
#include "../../include/lasc/matrix.hpp"
#include "../../include/lasc/vector.hpp"

void run_odr_b() {
  using F7 = lasc::FieldElement<7>;
  lasc::Vector<F7> v = {F7(3), F7(4)};
  lasc::Matrix<F7> m(2, 2);
  auto res = m + m;
  (void)res;
}

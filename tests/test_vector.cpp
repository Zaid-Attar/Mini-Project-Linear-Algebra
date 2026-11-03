#include "test_framework.hpp"
#include <lasc/field_element.hpp>
#include <lasc/vector.hpp>

TEST_CASE(VectorOps, ConstructionAndAccess) {
  using F97 = lasc::FieldElement<97>;
  lasc::Vector<F97> v(3);
  v[0] = F97(10);
  v[1] = F97(20);
  v[2] = F97(30);

  ASSERT_EQUALS(v.size(), 3ULL);
  ASSERT_EQUALS(v[0].value(), 10ULL);
  ASSERT_EQUALS(v[1].value(), 20ULL);
  ASSERT_EQUALS(v[2].value(), 30ULL);
}

TEST_CASE(VectorOps, AdditionAndScale) {
  using F97 = lasc::FieldElement<97>;
  lasc::Vector<F97> a({F97(3), F97(7), F97(2)});
  lasc::Vector<F97> b({F97(4), F97(1), F97(5)});

  auto c = a + b;
  ASSERT_EQUALS(c[0].value(), 7ULL);
  ASSERT_EQUALS(c[1].value(), 8ULL);
  ASSERT_EQUALS(c[2].value(), 7ULL);

  auto scaled = a * F97(2);
  ASSERT_EQUALS(scaled[0].value(), 6ULL);
  ASSERT_EQUALS(scaled[1].value(), 14ULL);
  ASSERT_EQUALS(scaled[2].value(), 4ULL);
}

TEST_CASE(VectorOps, DotProduct) {
  using F97 = lasc::FieldElement<97>;
  // [3, 7, 2] . [4, 1, 5] = 12 + 7 + 10 = 29 mod 97
  lasc::Vector<F97> a({F97(3), F97(7), F97(2)});
  lasc::Vector<F97> b({F97(4), F97(1), F97(5)});

  F97 dot_res = a.dot(b);
  ASSERT_EQUALS(dot_res.value(), 29ULL);
}

TEST_CASE(VectorErrors, DimensionMismatch) {
  using F97 = lasc::FieldElement<97>;
  lasc::Vector<F97> a(2);
  lasc::Vector<F97> b(3);

  ASSERT_THROWS((void)(a + b), lasc::VectorDimensionError);
  ASSERT_THROWS((void)(a.dot(b)), lasc::VectorDimensionError);
}

int main() {
  return lasc::test::TestRegistry::instance().run_all();
}

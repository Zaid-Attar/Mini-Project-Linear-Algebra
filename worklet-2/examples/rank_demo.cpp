#include <iostream>
#include <string>
#include <vector>
#include <rank.hpp>

// Prints a matrix and its rank, with a short note on why
template <typename T>
void show(const std::string& title, const lasc::Matrix<T>& m, const std::string& note) {
  std::cout << title << "\n" << m;
  std::cout << "rank = " << lasc::rank(m) << "   (" << note << ")\n\n";
}

int main() {
  std::cout << "------------------------- Rank Demo -------------------------\n";

  using F7 = lasc::FieldElement<7>;
  using F2 = lasc::FieldElement<2>;

  // 10 Full rank => rows are independent
  show("1. Full rank matrix over F_7:",
       lasc::Matrix<F7>({{F7(1), F7(2)},
                         {F7(3), F7(4)}}),
       "both rows are different, so rank 2");

  // 2) One row is a multiple of another
  show("2. Row 2 = 2 * Row 1 over F_7:",
       lasc::Matrix<F7>({{F7(1), F7(2), F7(3)},
                         {F7(2), F7(4), F7(6)}}),
       "second row adds nothing, so rank 1");

  // 3) Hidden dependence => Row 3 is a combination of Row 1 and Row 2 (mod 7)
  show("3. Hidden dependence over F_7:",
       lasc::Matrix<F7>({{F7(1), F7(2), F7(3)},
                         {F7(4), F7(5), F7(6)},
                         {F7(7), F7(8), F7(9)}}),
       "3 rows but only 2 are useful, so rank 2");

  // 4) Same numbers, different field, different rank
  std::cout << "4. Same matrix [[1,1],[1,-1]] in two different fields:\n";
  lasc::Matrix<F7> a7({{F7(1), F7(1)}, {F7(1), F7(-1)}});
  lasc::Matrix<F2> a2({{F2(1), F2(1)}, {F2(1), F2(-1)}});
  std::cout << "   rank over F_7 = " << lasc::rank(a7) << "\n";
  std::cout << "   rank over F_2 = " << lasc::rank(a2)
            << "   (because -1 = 1 in F_2, both rows become [1, 1])\n";

  return 0;
}
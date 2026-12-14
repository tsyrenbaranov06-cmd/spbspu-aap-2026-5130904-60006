#include <iostream>
#include <cstddef>
#include <limits>

namespace zorin {
  constexpr size_t min_size_for_grt_lss = 2;
  constexpr size_t min_size_for_div_rem = 2;
  constexpr int err_invalid_input = 1;
  constexpr int err_calculation = 2;

  bool isDivisible(int a, int b)
  {
    return b == -1 || a % b == 0;
  }

  void increment(size_t & count, bool & overflow)
  {
    if (count == std::numeric_limits< size_t >::max()) {
      overflow = true;
    } else {
      ++count;
    }
  }
}

int main()
{
  int prev_prev = 0;
  int prev = 0;
  size_t count = 0;
  size_t grt_lss_count = 0;
  size_t div_rem_count = 0;
  bool grt_overflow = false;
  bool div_overflow = false;
  int value = 0;
  while (std::cin >> value && value != 0) {
    if (count >= zorin::min_size_for_grt_lss && prev_prev > prev && prev > value) {
      zorin::increment(grt_lss_count, grt_overflow);
    }
    if (count >= 1 && zorin::isDivisible(value, prev)) {
      zorin::increment(div_rem_count, div_overflow);
    }
    prev_prev = prev;
    prev = value;
    if (count < zorin::min_size_for_div_rem) {
      ++count;
    }
  }
  if (!std::cin || value != 0) {
    std::cerr << "Error: invalid sequence\n";
    return zorin::err_invalid_input;
  }
  int code = 0;
  if (grt_overflow) {
    std::cerr << "Error: GRT-LSS overflow\n";
    code = zorin::err_calculation;
  } else {
    std::cout << grt_lss_count << '\n';
  }
  if (count < zorin::min_size_for_div_rem || div_overflow) {
    std::cerr << "Error: cannot calculate DIV-REM\n";
    code = zorin::err_calculation;
  } else {
    std::cout << div_rem_count << '\n';
  }
  return code;
}

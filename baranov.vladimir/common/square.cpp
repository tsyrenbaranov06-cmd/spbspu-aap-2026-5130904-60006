#include "square.hpp"
#include "shape-utilities.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace baranov
{
  Square::Square(const point_t& pos, double side):
    Rectangle(pos, side, side)
  {}

  Shape* Square::clone() const
  {
    return new Square(*this);
  }
}

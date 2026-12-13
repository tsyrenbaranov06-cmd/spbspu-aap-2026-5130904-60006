#ifndef SHAPE_UTILITIES_HPP
#define SHAPE_UTILITIES_HPP

#include <cstddef>
#include <iosfwd>
#include "shape.hpp"

namespace baranov
{
  constexpr double half = 0.5;
  void validateScaleFactor(double factor);
  void scaleShapes(Shape* const* shapes, std::size_t count, const point_t& pivot, double factor);
  void printFrame(std::ostream& out, const rectangle_t& frame);
  void printShapes(std::ostream& out, const Shape* const* shapes, std::size_t count);
}

#endif

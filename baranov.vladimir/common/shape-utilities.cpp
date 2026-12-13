#include "shape-utilities.hpp"
#include <algorithm>
#include <cmath>
#include <ostream>
#include <stdexcept>

namespace baranov
{
  void validateScaleFactor(double factor)
  {
    if (!std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be finite and positive");
    }
  }

  void scaleShapes(Shape* const* shapes, std::size_t count, const point_t& pivot, double factor)
  {
    validateScaleFactor(factor);
    if (!std::isfinite(pivot.x) || !std::isfinite(pivot.y))
    {
      throw std::invalid_argument("Scale point must be finite");
    }
    if (factor == 1.0)
    {
      return;
    }
    for (std::size_t i = 0; i < count; ++i)
    {
      Shape& shape = *shapes[i];
      const point_t before = shape.getFrameRect().pos;
      shape.scale(factor);
      const point_t after = shape.getFrameRect().pos;
      shape.move(pivot.x + (before.x - pivot.x) * factor - after.x, pivot.y + (before.y - pivot.y) * factor - after.y);
      const rectangle_t frame = shape.getFrameRect();
      const double area = shape.getArea();
      if (!std::isfinite(frame.pos.x) || !std::isfinite(frame.pos.y) || !std::isfinite(frame.width)
          || !std::isfinite(frame.height) || !std::isfinite(area) || area <= 0.0)
      {
        throw std::range_error("Scaled shape is outside the numeric range");
      }
    }
  }

  void printFrame(std::ostream& out, const rectangle_t& frame)
  {
    out << "center=(" << frame.pos.x << ", " << frame.pos.y << ")"
        << " width=" << frame.width << " height=" << frame.height;
  }

  void printShapes(std::ostream& out, const Shape* const* shapes, std::size_t count)
  {
    const rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x - first.width * half;
    double right = first.pos.x + first.width * half;
    double bottom = first.pos.y - first.height * half;
    double top = first.pos.y + first.height * half;
    double total_area = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      const double area = shapes[i]->getArea();
      total_area += area;
      left = std::min(left, frame.pos.x - frame.width * half);
      right = std::max(right, frame.pos.x + frame.width * half);
      bottom = std::min(bottom, frame.pos.y - frame.height * half);
      top = std::max(top, frame.pos.y + frame.height * half);
      out << "Shape " << i + 1 << " area=" << area << ' ';
      printFrame(out, frame);
      out << '\n';
    }
    const rectangle_t total_frame{
        right - left, top - bottom, {left + (right - left) * half, bottom + (top - bottom) * half}};
    out << "Total area=" << total_area << '\n' << "Total frame ";
    printFrame(out, total_frame);
    out << '\n';
  }
}

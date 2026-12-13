#include "rectangle.hpp"
#include "shape-utilities.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace baranov
{
  Rectangle::Rectangle(const point_t& pos, double width, double height):
    frame_{width, height, pos}
  {
    if (!std::isfinite(pos.x) || !std::isfinite(pos.y) || !std::isfinite(width) || !std::isfinite(height)
        || width <= 0.0 || height <= 0.0)
    {
      throw std::invalid_argument("Invalid rectangle");
    }
  }

  double Rectangle::getArea() const
  {
    return frame_.width * frame_.height;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return frame_;
  }

  void Rectangle::move(const point_t& pos)
  {
    frame_.pos = pos;
  }

  void Rectangle::move(double dx, double dy)
  {
    frame_.pos.x += dx;
    frame_.pos.y += dy;
  }

  void Rectangle::scale(double factor)
  {
    validateScaleFactor(factor);
    frame_.width *= factor;
    frame_.height *= factor;
  }

  Shape* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}

#include "triangle.hpp"
#include "shape-utilities.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace baranov
{
  Triangle::Triangle(const point_t& first, const point_t& second, const point_t& third):
    vertices_{first, second, third}
  {
    const double area = getArea();
    if (!std::isfinite(area) || area <= 0.0)
    {
      throw std::invalid_argument("Invalid triangle");
    }
  }

  double Triangle::getArea() const
  {
    const point_t& a = vertices_[0];
    const point_t& b = vertices_[1];
    const point_t& c = vertices_[2];
    return std::abs((b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x)) * half;
  }

  rectangle_t Triangle::getFrameRect() const
  {
    const double left = std::min({vertices_[0].x, vertices_[1].x, vertices_[2].x});
    const double right = std::max({vertices_[0].x, vertices_[1].x, vertices_[2].x});
    const double bottom = std::min({vertices_[0].y, vertices_[1].y, vertices_[2].y});
    const double top = std::max({vertices_[0].y, vertices_[1].y, vertices_[2].y});
    const double width = right - left;
    const double height = top - bottom;
    return {width, height, {left + width * half, bottom + height * half}};
  }

  void Triangle::move(const point_t& pos)
  {
    const point_t center = getCenter();
    move(pos.x - center.x, pos.y - center.y);
  }

  void Triangle::move(double dx, double dy)
  {
    for (point_t& vertex : vertices_)
    {
      vertex.x += dx;
      vertex.y += dy;
    }
  }

  void Triangle::scale(double factor)
  {
    validateScaleFactor(factor);
    const point_t center = getCenter();
    for (point_t& vertex : vertices_)
    {
      vertex.x = center.x + (vertex.x - center.x) * factor;
      vertex.y = center.y + (vertex.y - center.y) * factor;
    }
  }

  point_t Triangle::getCenter() const
  {
    const double vertex_count = 3.0;
    return {(vertices_[0].x + vertices_[1].x + vertices_[2].x) / vertex_count,
        (vertices_[0].y + vertices_[1].y + vertices_[2].y) / vertex_count};
  }

  Shape* Triangle::clone() const
  {
    return new Triangle(*this);
  }
}

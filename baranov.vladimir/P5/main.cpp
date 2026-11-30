#include <algorithm>
#include <cmath>
#include <cstddef>
#include <exception>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include "shape.hpp"

namespace baranov
{
  constexpr double half = 0.5;

  void validateScaleFactor(double factor)
  {
    if (!std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be finite and positive");
    }
  }

  class Rectangle: public Shape
  {
  public:
    Rectangle(const point_t& pos, double width, double height):
      frame_{width, height, pos}
    {
      if (!std::isfinite(pos.x) || !std::isfinite(pos.y) || !std::isfinite(width) || !std::isfinite(height)
          || width <= 0.0 || height <= 0.0)
      {
        throw std::invalid_argument("Invalid rectangle");
      }
    }

    double getArea() const override
    {
      return frame_.width * frame_.height;
    }

    rectangle_t getFrameRect() const override
    {
      return frame_;
    }

    void move(const point_t& pos) override
    {
      frame_.pos = pos;
    }

    void move(double dx, double dy) override
    {
      move({frame_.pos.x + dx, frame_.pos.y + dy});
    }

    void scale(double factor) override
    {
      validateScaleFactor(factor);
      frame_.width *= factor;
      frame_.height *= factor;
    }

  private:
    rectangle_t frame_;
  };

  class Square: public Shape
  {
  public:
    Square(const point_t& pos, double side):
      rectangle_(pos, side, side)
    {}

    double getArea() const override
    {
      return rectangle_.getArea();
    }

    rectangle_t getFrameRect() const override
    {
      return rectangle_.getFrameRect();
    }

    void move(const point_t& pos) override
    {
      rectangle_.move(pos);
    }

    void move(double dx, double dy) override
    {
      rectangle_.move(dx, dy);
    }

    void scale(double factor) override
    {
      rectangle_.scale(factor);
    }

  private:
    Rectangle rectangle_;
  };

  class Triangle: public Shape
  {
  public:
    Triangle(const point_t& first, const point_t& second, const point_t& third):
      vertices_{first, second, third}
    {
      const double area = getArea();
      if (!std::isfinite(area) || area <= 0.0)
      {
        throw std::invalid_argument("Invalid triangle");
      }
    }

    double getArea() const override
    {
      const point_t& first = vertices_[0];
      const point_t& second = vertices_[1];
      const point_t& third = vertices_[2];
      const double cross = (second.x - first.x) * (third.y - first.y) - (second.y - first.y) * (third.x - first.x);
      return std::abs(cross) * half;
    }

    rectangle_t getFrameRect() const override
    {
      const double left = std::min({vertices_[0].x, vertices_[1].x, vertices_[2].x});
      const double right = std::max({vertices_[0].x, vertices_[1].x, vertices_[2].x});
      const double bottom = std::min({vertices_[0].y, vertices_[1].y, vertices_[2].y});
      const double top = std::max({vertices_[0].y, vertices_[1].y, vertices_[2].y});
      const double width = right - left;
      const double height = top - bottom;
      return {width, height, {left + width * half, bottom + height * half}};
    }

    void move(const point_t& pos) override
    {
      const point_t center = getCenter();
      move(pos.x - center.x, pos.y - center.y);
    }

    void move(double dx, double dy) override
    {
      for (point_t& vertex : vertices_)
      {
        vertex.x += dx;
        vertex.y += dy;
      }
    }

    void scale(double factor) override
    {
      validateScaleFactor(factor);
      const point_t center = getCenter();
      for (point_t& vertex : vertices_)
      {
        vertex.x = center.x + (vertex.x - center.x) * factor;
        vertex.y = center.y + (vertex.y - center.y) * factor;
      }
    }

  private:
    point_t vertices_[3];

    point_t getCenter() const
    {
      const double vertex_count = 3.0;
      return {(vertices_[0].x + vertices_[1].x + vertices_[2].x) / vertex_count,
          (vertices_[0].y + vertices_[1].y + vertices_[2].y) / vertex_count};
    }
  };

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
      const point_t frame_before = shape.getFrameRect().pos;
      const point_t target{frame_before.x + (frame_before.x - pivot.x) * (factor - 1.0),
          frame_before.y + (frame_before.y - pivot.y) * (factor - 1.0)};
      shape.scale(factor);
      const point_t frame_after = shape.getFrameRect().pos;
      shape.move(target.x - frame_after.x, target.y - frame_after.y);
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

  void printShapes(std::ostream& out, const Shape* const* shapes, const char* const* names, std::size_t count)
  {
    const rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x - first.width * half;
    double right = first.pos.x + first.width * half;
    double bottom = first.pos.y - first.height * half;
    double top = first.pos.y + first.height * half;
    double total_area = 0.0;

    for (std::size_t i = 0; i < count; ++i)
    {
      const Shape& shape = *shapes[i];
      const rectangle_t frame = shape.getFrameRect();
      const double area = shape.getArea();
      total_area += area;
      left = std::min(left, frame.pos.x - frame.width * half);
      right = std::max(right, frame.pos.x + frame.width * half);
      bottom = std::min(bottom, frame.pos.y - frame.height * half);
      top = std::max(top, frame.pos.y + frame.height * half);
      out << names[i] << " area=" << area << ' ';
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

int main()
{
  try
  {
    const baranov::point_t rect_center{1.0, 2.0};
    const double rect_width = 4.0;
    const double rect_height = 2.0;
    baranov::Rectangle rectangle(rect_center, rect_width, rect_height);
    const baranov::point_t square_center{-3.0, 1.0};
    const double square_side = 2.0;
    baranov::Square square(square_center, square_side);
    const baranov::point_t triangle_first{2.0, -2.0};
    const baranov::point_t triangle_second{8.0, -2.0};
    const baranov::point_t triangle_third{2.0, 2.0};
    baranov::Triangle triangle(triangle_first, triangle_second, triangle_third);
    baranov::Shape* const shapes[] = {&rectangle, &square, &triangle};
    const char* const names[] = {"Rectangle", "Square", "Triangle"};
    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    const int precision = 10;
    std::cout << std::setprecision(precision) << "Before scaling\n";
    baranov::printShapes(std::cout, shapes, names, count);

    baranov::point_t pivot{};
    double factor = 0.0;
    std::cout << "Enter x y and a positive scale factor:\n";
    if (!(std::cin >> pivot.x >> pivot.y >> factor))
    {
      std::cerr << "Invalid scaling input\n";
      return 1;
    }
    baranov::scaleShapes(shapes, count, pivot, factor);
    std::cout << "After scaling\n";
    baranov::printShapes(std::cout, shapes, names, count);
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}

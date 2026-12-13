#include "composite-shape.hpp"
#include <exception>
#include <iomanip>
#include <iostream>
#include "../common/rectangle.hpp"
#include "../common/square.hpp"
#include "../common/triangle.hpp"
#include "../common/shape-utilities.hpp"

int main()
{
  try
  {
    const baranov::point_t rect_center{1.0, 2.0};
    const double rect_width = 4.0;
    const double rect_height = 2.0;
    const baranov::Rectangle rectangle(rect_center, rect_width, rect_height);
    const baranov::point_t square_center{-3.0, 1.0};
    const double square_side = 2.0;
    const baranov::Square square(square_center, square_side);
    const baranov::point_t triangle_first{2.0, -2.0};
    const baranov::point_t triangle_second{8.0, -2.0};
    const baranov::point_t triangle_third{2.0, 2.0};
    const baranov::Triangle triangle(triangle_first, triangle_second, triangle_third);
    baranov::CompositeShape figures;
    figures.append(rectangle);
    figures.append(square);
    figures.append(triangle);
    const std::size_t square_index = 1;
    baranov::Shape* const shapes[] = {&figures.first(), &figures.get(square_index), &figures.last()};
    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);
    const int precision = 10;
    std::cout << std::setprecision(precision) << "Before scaling\n";
    baranov::printShapes(std::cout, shapes, count);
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
    baranov::printShapes(std::cout, shapes, count);
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}


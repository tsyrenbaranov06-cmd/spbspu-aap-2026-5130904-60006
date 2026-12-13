#ifndef TRIANGLE_HPP
#define TRIANGLE_HPP

#include "shape.hpp"

namespace baranov
{
  class Triangle: public Shape
  {
  public:
    Triangle(const point_t& first, const point_t& second, const point_t& third);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    Shape* clone() const override;

  private:
    point_t vertices_[3];
    point_t getCenter() const;
  };
}

#endif

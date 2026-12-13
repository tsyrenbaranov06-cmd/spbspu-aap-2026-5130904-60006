#ifndef SQUARE_HPP
#define SQUARE_HPP

#include "rectangle.hpp"

namespace baranov
{
  class Square: public Rectangle
  {
  public:
    Square(const point_t& pos, double side);
    Shape* clone() const override;
  };
}

#endif

#ifndef MAKSIMOV_SQUARE_HPP
#define MAKSIMOV_SQUARE_HPP
#include "shape.hpp"

namespace maksimov
{
  class Square: public Shape
  {
  public:
    Square(point_t center, double a);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t target) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    point_t center_;
    double a_;
  };
}

#endif

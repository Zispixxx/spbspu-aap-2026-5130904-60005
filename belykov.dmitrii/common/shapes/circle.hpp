#ifndef CIRCLE_HPP
#define CIRCLE_HPP

#include "shape.hpp"

namespace belykov
{
  class Circle final : public Shape
  {
  public:
    Circle(const point_t& center, double radius);

    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;

  private:
    point_t center_;
    double radius_;
  };
}

#endif

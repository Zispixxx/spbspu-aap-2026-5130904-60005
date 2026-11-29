#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace belykov
{
  class Rectangle final : public Shape
  {
  public:
    Rectangle(const point_t& center, double width, double height);
    Rectangle(const point_t& left_bottom, const point_t& right_top);

    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;

  private:
    point_t center_;
    double width_;
    double height_;
  };
}

#endif

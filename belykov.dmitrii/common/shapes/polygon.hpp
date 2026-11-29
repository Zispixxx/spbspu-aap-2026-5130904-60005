#ifndef POLYGON_HPP
#define POLYGON_HPP

#include "shape.hpp"
#include <cstddef>

namespace belykov
{
  class Polygon final : public Shape
  {
  public:
    Polygon(const point_t* vertices, size_t count);
    ~Polygon() override;

    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;

  private:
    point_t* vertices_;
    size_t count_;
    point_t center_;
  };
}

#endif

#include "shapes/circle.hpp"
#include "shapes/base-types.hpp"

#include <cmath>
#include <stdexcept>

namespace belykov
{
  const double k_pi = 3.14159265358979323846;
  const double k_diameter_factor = 2.0;

  Circle::Circle(const point_t &center, double radius):
    center_(center),
    radius_(radius)
  {
    if (!std::isfinite(radius) || radius <= 0.0)
    {
      throw std::invalid_argument("Circle: radius must be positive and finite");
    }
    if (!std::isfinite(center_.x) || !std::isfinite(center_.y))
    {
      throw std::invalid_argument("Circle: invalid center coordinates");
    }
  }

  double Circle::getArea() const noexcept
  {
    return k_pi * radius_ * radius_;
  }

  rectangle_t Circle::getFrameRect() const noexcept
  {
    return {k_diameter_factor * radius_, k_diameter_factor * radius_, center_};
  }

  void Circle::move(const point_t &p)
  {
    if (!std::isfinite(p.x) || !std::isfinite(p.y))
    {
      throw std::invalid_argument("Circle: invalid new center");
    }
    center_ = p;
  }

  void Circle::move(double dx, double dy)
  {
    const double new_x = center_.x + dx;
    const double new_y = center_.y + dy;
    if (!std::isfinite(new_x) || !std::isfinite(new_y))
    {
      throw std::invalid_argument("Circle: move causes overflow");
    }
    center_.x = new_x;
    center_.y = new_y;
  }

  void Circle::scale(double k)
  {
    if (!(k > 0.0) || !std::isfinite(k))
    {
      throw std::invalid_argument("Circle: scale factor must be positive and finite");
    }
    const double new_radius = radius_ * k;
    if (!std::isfinite(new_radius))
    {
      throw std::invalid_argument("Circle: scale causes overflow");
    }
    radius_ = new_radius;
  }
}

#include "shapes/rectangle.hpp"
#include "shapes/base-types.hpp"

#include <cmath>
#include <stdexcept>

namespace belykov
{
  namespace
  {
    const double k_half = 2.0;

    bool isFinite(const point_t& p)
    {
      return std::isfinite(p.x) && std::isfinite(p.y);
    }

    void validate(const point_t& center, double width, double height)
    {
      const double area = width * height;
      bool ok = isFinite(center);
      ok = ok && std::isfinite(width) && std::isfinite(height);
      ok = ok && std::isfinite(area) && (width > 0.0) && (height > 0.0);
      if (!ok)
      {
        throw std::invalid_argument("Rectangle: invalid or overflowing parameters");
      }
    }
  }

  Rectangle::Rectangle(const point_t& center, double width, double height):
    center_(center),
    width_(width),
    height_(height)
  {
    validate(center_, width_, height_);
  }

  Rectangle::Rectangle(const point_t& left_bottom, const point_t& right_top):
    center_{(left_bottom.x + right_top.x) / k_half, (left_bottom.y + right_top.y) / k_half},
    width_(right_top.x - left_bottom.x),
    height_(right_top.y - left_bottom.y)
  {
    validate(center_, width_, height_);
  }

  double Rectangle::getArea() const noexcept
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const noexcept
  {
    return {width_, height_, center_};
  }

  void Rectangle::move(const point_t& p)
  {
    const point_t new_center = p;
    validate(new_center, width_, height_);
    center_ = new_center;
  }

  void Rectangle::move(double dx, double dy)
  {
    point_t new_center = center_;
    new_center.x += dx;
    new_center.y += dy;
    validate(new_center, width_, height_);
    center_ = new_center;
  }

  void Rectangle::scale(double k)
  {
    if (!(k > 0.0) || !std::isfinite(k))
    {
      throw std::invalid_argument("Rectangle: scale factor must be positive and finite");
    }
    const double new_width = width_ * k;
    const double new_height = height_ * k;
    validate(center_, new_width, new_height);
    width_ = new_width;
    height_ = new_height;
  }
}

#include "shapes/polygon.hpp"
#include "shapes/base-types.hpp"

#include <cmath>
#include <cstddef>
#include <stdexcept>

namespace belykov
{
  namespace
  {
    const double k_half = 2.0;
    const size_t k_min_vertices = 3;

    bool isFinite(const point_t& p)
    {
      return std::isfinite(p.x) && std::isfinite(p.y);
    }

    point_t computeCenter(const point_t* vertices, size_t count)
    {
      double sum_x = 0.0;
      double sum_y = 0.0;
      for (size_t i = 0; i < count; ++i)
      {
        sum_x += vertices[i].x;
        sum_y += vertices[i].y;
      }
      return {sum_x / count, sum_y / count};
    }

    void validate(const point_t* vertices, size_t count, const point_t& center)
    {
      if (count < k_min_vertices)
      {
        throw std::invalid_argument("Polygon: at least 3 vertices required");
      }
      if (!isFinite(center))
      {
        throw std::invalid_argument("Polygon: invalid center");
      }
      for (size_t i = 0; i < count; ++i)
      {
        if (!isFinite(vertices[i]))
        {
          throw std::invalid_argument("Polygon: invalid vertex");
        }
      }
    }
  }

  Polygon::Polygon(const point_t* vertices, size_t count):
    count_(count)
  {
    if (count < k_min_vertices)
    {
      throw std::invalid_argument("Polygon: at least 3 vertices required");
    }
    vertices_ = new point_t[count_];
    for (size_t i = 0; i < count_; ++i)
    {
      vertices_[i] = vertices[i];
    }
    center_ = computeCenter(vertices_, count_);
    validate(vertices_, count_, center_);
  }

  Polygon::~Polygon()
  {
    delete[] vertices_;
  }

  double Polygon::getArea() const noexcept
  {
    double area = 0.0;
    for (size_t i = 0; i < count_; ++i)
    {
      const size_t j = (i + 1) % count_;
      area += vertices_[i].x * vertices_[j].y - vertices_[j].x * vertices_[i].y;
    }
    return std::abs(area) / k_half;
  }

  rectangle_t Polygon::getFrameRect() const noexcept
  {
    double min_x = vertices_[0].x, max_x = vertices_[0].x;
    double min_y = vertices_[0].y, max_y = vertices_[0].y;
    for (size_t i = 1; i < count_; ++i)
    {
      if (vertices_[i].x < min_x)
      {
        min_x = vertices_[i].x;
      }
      if (vertices_[i].x > max_x)
      {
        max_x = vertices_[i].x;
      }
      if (vertices_[i].y < min_y)
      {
        min_y = vertices_[i].y;
      }
      if (vertices_[i].y > max_y)
      {
        max_y = vertices_[i].y;
      }
    }
    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / k_half, (min_y + max_y) / k_half}};
  }

  void Polygon::move(const point_t& p)
  {
    const double dx = p.x - center_.x;
    const double dy = p.y - center_.y;
    move(dx, dy);
  }

  void Polygon::move(double dx, double dy)
  {
    point_t new_center = center_;
    new_center.x += dx;
    new_center.y += dy;
    validate(vertices_, count_, new_center);
    for (size_t i = 0; i < count_; ++i)
    {
      vertices_[i].x += dx;
      vertices_[i].y += dy;
    }
    center_ = new_center;
  }

  void Polygon::scale(double k)
  {
    if (!(k > 0.0) || !std::isfinite(k))
    {
      throw std::invalid_argument("Polygon: scale factor must be positive and finite");
    }
    point_t* const new_vertices = new point_t[count_];
    for (size_t i = 0; i < count_; ++i)
    {
      new_vertices[i].x = center_.x + (vertices_[i].x - center_.x) * k;
      new_vertices[i].y = center_.y + (vertices_[i].y - center_.y) * k;
    }
    const point_t new_center = computeCenter(new_vertices, count_);
    validate(new_vertices, count_, new_center);
    delete[] vertices_;
    vertices_ = new_vertices;
    center_ = new_center;
  }
}

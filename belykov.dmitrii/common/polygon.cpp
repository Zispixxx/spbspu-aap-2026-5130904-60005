#include "shapes/polygon.hpp"
#include "shapes/base-types.hpp"

#include <cmath>
#include <stdexcept>

namespace belykov
{
  namespace
  {
    bool isFinite(const point_t& p)
    {
      return std::isfinite(p.x) && std::isfinite(p.y);
    }

    point_t computeCenter(const point_t* vertices, size_t count)
    {
      double sumX = 0.0;
      double sumY = 0.0;
      for (size_t i = 0; i < count; ++i)
      {
        sumX += vertices[i].x;
        sumY += vertices[i].y;
      }
      return {sumX / count, sumY / count};
    }

    void validate(const point_t* vertices, size_t count, const point_t& center)
    {
      if (count < 3)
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
    if (count < 3)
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
      size_t j = (i + 1) % count_;
      area += vertices_[i].x * vertices_[j].y - vertices_[j].x * vertices_[i].y;
    }
    return std::abs(area) / 2.0;
  }

  rectangle_t Polygon::getFrameRect() const noexcept
  {
    double minX = vertices_[0].x, maxX = vertices_[0].x;
    double minY = vertices_[0].y, maxY = vertices_[0].y;
    for (size_t i = 1; i < count_; ++i)
    {
      if (vertices_[i].x < minX)
      {
        minX = vertices_[i].x;
      }
      if (vertices_[i].x > maxX)
      {
        maxX = vertices_[i].x;
      }
      if (vertices_[i].y < minY)
      {
        minY = vertices_[i].y;
      }
      if (vertices_[i].y > maxY)
      {
        maxY = vertices_[i].y;
      }
    }
    return {maxX - minX, maxY - minY, {(minX + maxX) / 2.0, (minY + maxY) / 2.0}};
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

    point_t* new_vertices = new point_t[count_];
    for (size_t i = 0; i < count_; ++i)
    {
      new_vertices[i].x = center_.x + (vertices_[i].x - center_.x) * k;
      new_vertices[i].y = center_.y + (vertices_[i].y - center_.y) * k;
    }

    point_t new_center = computeCenter(new_vertices, count_);
    validate(new_vertices, count_, new_center);

    delete[] vertices_;
    vertices_ = new_vertices;
    center_ = new_center;
  }
}

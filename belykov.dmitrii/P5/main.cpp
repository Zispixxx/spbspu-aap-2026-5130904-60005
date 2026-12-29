#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/circle.hpp"
#include "../common/shapes/polygon.hpp"
#include "../common/shapes/shape.hpp"
#include "../common/shapes/base-types.hpp"

#include <cstddef>
#include <cstdlib>
#include <exception>
#include <iostream>

namespace belykov
{
  namespace
  {
    const double k_half = 2.0;
    const double k_rect_w = 10.0;
    const double k_rect_h = 5.0;
    const double k_rect_cx = 2.0;
    const double k_rect_cy = 3.0;
    const double k_rect_lb = -5.0;
    const double k_rect_rt = 5.0;
    const double k_circle_x = 1.2;
    const double k_circle_y = -2.14;
    const double k_circle_r = 5.0;
    const std::size_t k_poly_count = 4;

    void createShapes(Shape** shapes)
    {
      const point_t vertices[] = {{0.0, 0.0}, {4.0, 0.0}, {4.0, 3.0}, {0.0, 3.0}};
      std::size_t index = 0;
      shapes[index++] = new Rectangle({k_rect_cx, k_rect_cy}, k_rect_w, k_rect_h);
      shapes[index++] = new Rectangle({k_rect_lb, k_rect_lb}, {k_rect_rt, k_rect_rt});
      shapes[index++] = new Circle({k_circle_x, k_circle_y}, k_circle_r);
      shapes[index] = new Polygon(vertices, k_poly_count);
    }

    void printShape(const Shape* shape)
    {
      const rectangle_t frame = shape->getFrameRect();
      std::cout << shape->getArea() << " " << frame.width << " " << frame.height << " " << frame.pos.x << " "
                << frame.pos.y << "\n";
    }

    void printShapesInfo(const Shape* const* shapes, std::size_t count)
    {
      double total_area = 0.0;
      const rectangle_t first = shapes[0]->getFrameRect();
      double min_x = first.pos.x - first.width / k_half;
      double max_x = first.pos.x + first.width / k_half;
      double min_y = first.pos.y - first.height / k_half;
      double max_y = first.pos.y + first.height / k_half;

      for (std::size_t i = 0; i < count; ++i)
      {
        printShape(shapes[i]);
        total_area += shapes[i]->getArea();

        const rectangle_t frame = shapes[i]->getFrameRect();
        const double left = frame.pos.x - frame.width / k_half;
        const double right = frame.pos.x + frame.width / k_half;
        const double bottom = frame.pos.y - frame.height / k_half;
        const double top = frame.pos.y + frame.height / k_half;

        if (left < min_x)
        {
          min_x = left;
        }
        if (right > max_x)
        {
          max_x = right;
        }
        if (bottom < min_y)
        {
          min_y = bottom;
        }
        if (top > max_y)
        {
          max_y = top;
        }
      }

      std::cout << total_area << " " << max_x - min_x << " " << max_y - min_y << " " << (min_x + max_x) / k_half << " "
                << (min_y + max_y) / k_half << "\n";
    }

    void scaleAll(Shape* const* shapes, std::size_t count, const point_t& pivot, double coefficient)
    {
      for (std::size_t i = 0; i < count; ++i)
      {
        const point_t before = shapes[i]->getFrameRect().pos;
        shapes[i]->move(pivot);
        const point_t after = shapes[i]->getFrameRect().pos;
        shapes[i]->scale(coefficient);
        shapes[i]->move((before.x - after.x) * coefficient, (before.y - after.y) * coefficient);
      }
    }
  }
}

int main()
{
  using namespace belykov;

  const std::size_t count = 4;
  Shape* shapes[count] = {};
  int result = EXIT_FAILURE;
  try
  {
    createShapes(shapes);

    printShapesInfo(shapes, count);

    point_t pivot = {0.0, 0.0};
    double coefficient = 0.0;

    if (!(std::cin >> pivot.x >> pivot.y >> coefficient) || coefficient <= 0.0)
    {
      std::cerr << "Invalid input\n";
    }
    else
    {
      scaleAll(shapes, count, pivot, coefficient);
      printShapesInfo(shapes, count);
      result = EXIT_SUCCESS;
    }
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
  }

  for (std::size_t i = 0; i < count; ++i)
  {
    delete shapes[i];
  }
  return result;
}

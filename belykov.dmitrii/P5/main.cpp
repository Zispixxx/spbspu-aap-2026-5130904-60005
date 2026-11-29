#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/circle.hpp"
#include "../common/shapes/polygon.hpp"

#include <cstddef>
#include <iostream>
#include <stdexcept>

namespace belykov
{
  namespace
  {
    const double k_half = 2.0;

    void printFrame(const rectangle_t& r)
    {
      std::cout << "Width: " << r.width << ", height: " << r.height << ", center: (" << r.pos.x << ", " << r.pos.y
                << ")\n";
    }

    void printShapesInfo(const Shape* const* shapes, const char* const* names, std::size_t count)
    {
      double total_area = 0.0;
      rectangle_t first = shapes[0]->getFrameRect();
      double min_x = first.pos.x - first.width / k_half;
      double max_x = first.pos.x + first.width / k_half;
      double min_y = first.pos.y - first.height / k_half;
      double max_y = first.pos.y + first.height / k_half;

      for (std::size_t i = 0; i < count; ++i)
      {
        const double area = shapes[i]->getArea();
        const rectangle_t frame = shapes[i]->getFrameRect();

        std::cout << names[i] << ":\n";
        std::cout << "  Area: " << area << "\n";
        std::cout << "  Frame: ";
        printFrame(frame);

        total_area += area;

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

      std::cout << "Total area: " << total_area << "\n";
      std::cout << "Overall frame: "
                << "Width: " << max_x - min_x << ", height: " << max_y - min_y << ", center: ("
                << (min_x + max_x) / k_half << ", " << (min_y + max_y) / k_half << ")\n";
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
  const char* names[count] = {"Rectangle (center)", "Rectangle (corners)", "Circle", "Polygon"};

  try
  {
    shapes[0] = new Rectangle({2.0, 3.0}, 10.0, 5.0);
    shapes[1] = new Rectangle({-5.0, -5.0}, {5.0, 5.0});
    shapes[2] = new Circle({1.2, -2.14}, 5.0);
    const point_t vertices[] = {{0.0, 0.0}, {4.0, 0.0}, {4.0, 3.0}, {0.0, 3.0}};
    shapes[3] = new Polygon(vertices, 4);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Creation error: " << e.what() << "\n";
    for (std::size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
    return 1;
  }

  std::cout << "Before scaling\n";
  printShapesInfo(shapes, names, count);

  point_t pivot = {0.0, 0.0};
  double coefficient = 0.0;

  std::cout << "\nEnter pivot point (x y) and coefficient: ";
  if (!(std::cin >> pivot.x >> pivot.y >> coefficient) || coefficient <= 0.0)
  {
    std::cerr << "Invalid input: need x, y and positive k.\n";
    for (std::size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
    return 1;
  }

  try
  {
    scaleAll(shapes, count, pivot, coefficient);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Scaling error: " << e.what() << "\n";
    for (std::size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
    return 1;
  }

  std::cout << "\n After scaling\n";
  printShapesInfo(shapes, names, count);

  for (std::size_t i = 0; i < count; ++i)
  {
    delete shapes[i];
  }
  return 0;
}

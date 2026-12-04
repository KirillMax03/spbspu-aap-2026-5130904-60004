#include <cstddef>
#include <exception>
#include <iostream>
#include <utility>
#include "composite-shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/regular.hpp"
#include "../common/square.hpp"

namespace maksimov
{
  const double two = 2.0;

  static rectangle_t computeBoundingFrame(const CompositeShape &comp)
  {
    double min_x = 0.0;
    double max_x = 0.0;
    double min_y = 0.0;
    double max_y = 0.0;
    for (std::size_t i = 0; i < comp.size(); ++i)
    {
      const rectangle_t frame = comp.get(i).getFrameRect();
      const double left = frame.pos.x - frame.width / two;
      const double right = frame.pos.x + frame.width / two;
      const double bottom = frame.pos.y - frame.height / two;
      const double top = frame.pos.y + frame.height / two;
      if (i == 0 || left < min_x)
      {
        min_x = left;
      }
      if (i == 0 || right > max_x)
      {
        max_x = right;
      }
      if (i == 0 || bottom < min_y)
      {
        min_y = bottom;
      }
      if (i == 0 || top > max_y)
      {
        max_y = top;
      }
    }
    const point_t center{(min_x + max_x) / two, (min_y + max_y) / two};
    return rectangle_t{center, max_x - min_x, max_y - min_y};
  }

  static void printRect(const rectangle_t &frame)
  {
    std::cout << "Center (" << frame.pos.x << "; " << frame.pos.y << "), "
              << "width " << frame.width << ", height " << frame.height;
  }

  static void printInfo(const CompositeShape &comp)
  {
    double total = 0.0;
    for (std::size_t i = 0; i < comp.size(); ++i)
    {
      const double area = comp.get(i).getArea();
      total += area;
      std::cout << "Figure: " << (i + 1) << " area " << area << "\n";
      std::cout << "Bounding rectangle: ";
      printRect(comp.get(i).getFrameRect());
      std::cout << "\n";
    }
    std::cout << "Total: " << total << "\n";
    std::cout << "Common bounding rectangle: ";
    printRect(computeBoundingFrame(comp));
    std::cout << "\n";
  }

  static void scaleAll(CompositeShape &comp, point_t *centers, const point_t pivot, const double k)
  {
    for (std::size_t i = 0; i < comp.size(); ++i)
    {
      const double dx = (k - 1.0) * (centers[i].x - pivot.x);
      const double dy = (k - 1.0) * (centers[i].y - pivot.y);
      comp.get(i).scale(k);
      comp.get(i).move(dx, dy);
      centers[i].x += dx;
      centers[i].y += dy;
    }
  }
}

int main()
{
  try
  {
    const double rectangle_width = 4.0;
    const double rectangle_height = 2.0;
    const double square_x = 5.0;
    const double square_y = 1.0;
    const double square_side = 3.0;
    const double hexagon_x = -3.0;
    const double hexagon_y = 2.0;
    const double hexagon_radius = 2.0;
    const double hexagon_vertices = 6.0;
    const double triangle_x = 2.0;
    const double triangle_y = -4.0;
    const double triangle_radius = 1.5;
    const double triangle_vertices = 3.0;

    const maksimov::Rectangle rect({0.0, 0.0}, rectangle_width, rectangle_height);
    const maksimov::Square square({square_x, square_y}, square_side);
    const maksimov::Regular hexagon({hexagon_x, hexagon_y}, hexagon_radius, hexagon_vertices);
    const maksimov::Regular triangle({triangle_x, triangle_y}, triangle_radius, triangle_vertices);

    maksimov::CompositeShape figures;
    figures.append(rect);
    figures.append(square);
    figures.preappend(hexagon);
    figures.add(2, triangle);

    maksimov::CompositeShape backup(figures);
    const maksimov::CompositeShape moved(std::move(backup));
    std::cout << "Moved copy size: " << moved.size() << "\n";

    std::cout << "Before scaling:\n";
    maksimov::printInfo(figures);

    maksimov::point_t pivot{0.0, 0.0};
    std::cout << "Enter scaling point (x y): ";
    if (!(std::cin >> pivot.x >> pivot.y))
    {
      std::cerr << "Error: point coordinates must be numbers\n";
      return 1;
    }

    double k = 0.0;
    std::cout << "Enter scaling coefficient: ";
    if (!(std::cin >> k))
    {
      std::cerr << "Error: coefficient must be a number\n";
      return 1;
    }
    if (k <= 0.0)
    {
      std::cerr << "Error: coefficient must be positive\n";
      return 1;
    }

    maksimov::point_t centers[] = {
      {hexagon_x, hexagon_y},
      {0.0, 0.0},
      {triangle_x, triangle_y},
      {square_x, square_y},
    };

    maksimov::scaleAll(figures, centers, pivot, k);
    std::cout << "After scaling:\n";
    maksimov::printInfo(figures);
  }
  catch (const std::exception &e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 2;
  }

  return 0;
}

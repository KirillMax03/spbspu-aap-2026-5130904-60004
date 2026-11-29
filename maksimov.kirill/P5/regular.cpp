#include "regular.hpp"
#include <cmath>
#include <cstddef>
#include <stdexcept>

namespace maksimov
{
  namespace detail
  {
    const double pi = 3.14159265358979323846;
    const double minVertexCount = 3;
  }
}

maksimov::Regular::Regular(point_t center, double R, double n):
  center_(center),
  R_(R),
  n_(n)
{
  if (R <= 0)
  {
    throw std::invalid_argument("Radius must be positive");
  }
  if (n < detail::minVertexCount || std::floor(n) != n)
  {
    throw std::invalid_argument("Number of vertices must be an integer not less than 3");
  }
}

double maksimov::Regular::getArea() const
{
  return n_ * R_ * R_ * std::sin(2.0 * detail::pi / n_) / 2.0;
}

maksimov::rectangle_t maksimov::Regular::getFrameRect() const
{
  const std::size_t count = static_cast< std::size_t >(n_);
  double minX = 0.0;
  double maxX = 0.0;
  double minY = 0.0;
  double maxY = 0.0;
  for (std::size_t i = 0; i < count; ++i)
  {
    const double angle = 2.0 * detail::pi * i / n_;
    const double x = center_.x + R_ * std::cos(angle);
    const double y = center_.y + R_ * std::sin(angle);
    if (i == 0 || x < minX)
    {
      minX = x;
    }
    if (i == 0 || x > maxX)
    {
      maxX = x;
    }
    if (i == 0 || y < minY)
    {
      minY = y;
    }
    if (i == 0 || y > maxY)
    {
      maxY = y;
    }
  }
  const point_t center{(minX + maxX) / 2.0, (minY + maxY) / 2.0};
  return rectangle_t{center, maxX - minX, maxY - minY};
}

void maksimov::Regular::move(point_t target)
{
  center_ = target;
}

void maksimov::Regular::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void maksimov::Regular::scale(double k)
{
  if (k <= 0)
  {
    throw std::invalid_argument("Scale coefficient must be positive");
  }
  R_ *= k;
}

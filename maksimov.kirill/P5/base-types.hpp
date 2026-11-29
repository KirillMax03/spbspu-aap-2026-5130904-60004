#ifndef MAKSIMOV_BASE_TYPES_HPP
#define MAKSIMOV_BASE_TYPES_HPP

namespace maksimov
{
  struct point_t
  {
    double x;
    double y;
  };

  struct rectangle_t
  {
    point_t pos;
    double width;
    double height;
  };
}

#endif

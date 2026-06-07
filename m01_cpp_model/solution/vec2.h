// vec2.h — reference solution.
#ifndef M01_SOLUTION_VEC2_H_
#define M01_SOLUTION_VEC2_H_

namespace solution {

struct Vec2 {
  double x;
  double y;
};

Vec2 Add(const Vec2& a, const Vec2& b);
double Dot(const Vec2& a, const Vec2& b);
double LengthSquared(const Vec2& v);

}  // namespace solution

#endif  // M01_SOLUTION_VEC2_H_

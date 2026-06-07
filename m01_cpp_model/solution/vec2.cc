// vec2.cc — reference solution.
#include "solution/vec2.h"

namespace solution {

Vec2 Add(const Vec2& a, const Vec2& b) { return Vec2{a.x + b.x, a.y + b.y}; }

double Dot(const Vec2& a, const Vec2& b) { return a.x * b.x + a.y * b.y; }

double LengthSquared(const Vec2& v) { return Dot(v, v); }

}  // namespace solution

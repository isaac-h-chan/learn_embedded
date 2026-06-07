// vec2.h — declarations for a 2D vector and operations on it.

#ifndef M01_EXERCISE_VEC2_H_
#define M01_EXERCISE_VEC2_H_

namespace exercise {

// A plain 2D vector. Defining a struct in a header is fine (it's a type, not an ODR
// "definition" the way a function body is). m04 goes deep on structs/classes.
struct Vec2 {
  double x;
  double y;
};

// Component-wise addition: {a.x+b.x, a.y+b.y}.
Vec2 Add(const Vec2& a, const Vec2& b);

// Dot product: a.x*b.x + a.y*b.y.
double Dot(const Vec2& a, const Vec2& b);

// Squared length of v == Dot(v, v). (No sqrt — see exercise README.)
double LengthSquared(const Vec2& v);

}  // namespace exercise

#endif  // M01_EXERCISE_VEC2_H_

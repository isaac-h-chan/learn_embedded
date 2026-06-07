// vec2.cc — TODO: write the definitions matching vec2.h.

#include "exercise/vec2.h"

namespace exercise {

// Component-wise addition: {a.x+b.x, a.y+b.y}.
Vec2 Add(const Vec2& a, const Vec2& b) {
	return {a.x + b.x, a.y + b.y};
}

// Dot product: a.x*b.x + a.y*b.y.
double Dot(const Vec2& a, const Vec2& b) {
	return a.x * b.x + a.y * b.y;
}

// Squared length of v == Dot(v, v). (No sqrt — see exercise README.)
double LengthSquared(const Vec2& v) {
	return Dot(v, v);
}

}  // namespace exercise

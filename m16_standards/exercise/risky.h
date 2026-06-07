#ifndef M16_EXERCISE_RISKY_H_
#define M16_EXERCISE_RISKY_H_
namespace exercise {
constexpr int kNotFound = -1;   // use this instead of a bare -1
int SumFirstN(const int* data, int n);
int FindIndex(const int* data, int n, int target);
}  // namespace exercise
#endif  // M16_EXERCISE_RISKY_H_

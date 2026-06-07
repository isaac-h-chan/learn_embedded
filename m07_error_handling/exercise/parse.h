#ifndef M07_EXERCISE_PARSE_H_
#define M07_EXERCISE_PARSE_H_
#include "exercise/result.h"
namespace exercise {
enum class Status { kCodeTooLow, kCodeTooHigh, kDivideByZero };
Result<int, Status> ParseCommandCode(int raw);   // valid range [1,100]
Result<int, Status> Divide(int a, int b);
}  // namespace exercise
#endif  // M07_EXERCISE_PARSE_H_

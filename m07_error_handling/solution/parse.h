#ifndef M07_SOLUTION_PARSE_H_
#define M07_SOLUTION_PARSE_H_
#include "solution/result.h"
namespace solution {
enum class Status { kCodeTooLow, kCodeTooHigh, kDivideByZero };
Result<int, Status> ParseCommandCode(int raw);
Result<int, Status> Divide(int a, int b);
}  // namespace solution
#endif  // M07_SOLUTION_PARSE_H_

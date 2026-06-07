#include "solution/parse.h"
namespace solution {
Result<int, Status> ParseCommandCode(int raw) {
  if (raw < 1)   return Result<int, Status>::Err(Status::kCodeTooLow);
  if (raw > 100) return Result<int, Status>::Err(Status::kCodeTooHigh);
  return Result<int, Status>::Ok(raw);
}
Result<int, Status> Divide(int a, int b) {
  if (b == 0) return Result<int, Status>::Err(Status::kDivideByZero);
  return Result<int, Status>::Ok(a / b);
}
}  // namespace solution

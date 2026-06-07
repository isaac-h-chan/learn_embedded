// parse.cc — compiled -fno-exceptions. Implement the TODOs (no throw).
#include "exercise/parse.h"
namespace exercise {

Result<int, Status> ParseCommandCode(int raw) {
  // TODO: raw < 1 -> Err(kCodeTooLow); raw > 100 -> Err(kCodeTooHigh); else Ok(raw).
  return Result<int, Status>::Err(Status::kCodeTooLow);  // replace
}

Result<int, Status> Divide(int a, int b) {
  // TODO: b == 0 -> Err(kDivideByZero); else Ok(a / b).
  return Result<int, Status>::Err(Status::kDivideByZero);  // replace
}

}  // namespace exercise

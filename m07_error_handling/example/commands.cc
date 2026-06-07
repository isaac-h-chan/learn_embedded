// commands.cc — compiled with -fno-exceptions (see BUILD copts). No throw allowed here.
#include "example/commands.h"

namespace example {

Status ValidateStatus(int code, int* normalized_out) {
  if (normalized_out == nullptr) return Status::kNullOut;
  if (code < 1)   return Status::kCodeTooLow;
  if (code > 100) return Status::kCodeTooHigh;
  *normalized_out = code;
  return Status::kOk;
}

std::optional<int> ValidateOptional(int code) {
  if (code < 1 || code > 100) return std::nullopt;
  return code;
}

const char* StatusName(Status s) {
  switch (s) {
    case Status::kOk:         return "Ok";
    case Status::kCodeTooLow: return "CodeTooLow";
    case Status::kCodeTooHigh:return "CodeTooHigh";
    case Status::kNullOut:    return "NullOut";
  }
  return "Unknown";
}

}  // namespace example

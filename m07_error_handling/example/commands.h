// commands.h — the same "validate a command code" task, three error-handling ways.
#ifndef M07_EXAMPLE_COMMANDS_H_
#define M07_EXAMPLE_COMMANDS_H_

#include <optional>

namespace example {

// Strongly-typed status (Pattern A). enum class -> no implicit int conversions, no clashes.
enum class Status {
  kOk,
  kCodeTooLow,
  kCodeTooHigh,
  kNullOut,
};

// Valid command codes are in [1, 100]. Three ways to report validity:

// Pattern A: status code + out-parameter. [[nodiscard]] -> caller must not ignore status.
[[nodiscard]] Status ValidateStatus(int code, int* normalized_out);

// Pattern B: optional — "the normalized code, or nothing". No error detail.
std::optional<int> ValidateOptional(int code);

// (Pattern C — Result<T,E> — is built in the exercise.)

const char* StatusName(Status s);  // for printing

}  // namespace example

#endif  // M07_EXAMPLE_COMMANDS_H_

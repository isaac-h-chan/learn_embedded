// result.h — a value-or-error type. Header-only template. Implement the TODOs.
#ifndef M07_EXERCISE_RESULT_H_
#define M07_EXERCISE_RESULT_H_

namespace exercise {

template <typename T, typename E>
class Result {
 public:
  // TODO: factory for a success result.
  static Result Ok(const T& value) {
    // Build a Result holding `value`, ok_ = true.
    Result r;
    // r.ok_ = ...; r.value_ = ...;
    return r;
  }

  // TODO: factory for an error result.
  static Result Err(const E& error) {
    Result r;
    // r.ok_ = ...; r.error_ = ...;
    return r;
  }

  bool ok() const { return ok_; }            // (already correct once ok_ is set)
  const T& value() const { return value_; }  // valid when ok()
  const E& error() const { return error_; }  // valid when !ok()

 private:
  Result() = default;   // force construction via Ok/Err
  bool ok_ = false;
  T value_{};
  E error_{};
};

}  // namespace exercise

#endif  // M07_EXERCISE_RESULT_H_

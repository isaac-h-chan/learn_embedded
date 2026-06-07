#ifndef M07_SOLUTION_RESULT_H_
#define M07_SOLUTION_RESULT_H_
namespace solution {
template <typename T, typename E>
class Result {
 public:
  static Result Ok(const T& value) {
    Result r;
    r.ok_ = true;
    r.value_ = value;
    return r;
  }
  static Result Err(const E& error) {
    Result r;
    r.ok_ = false;
    r.error_ = error;
    return r;
  }
  bool ok() const { return ok_; }
  const T& value() const { return value_; }
  const E& error() const { return error_; }
 private:
  Result() = default;
  bool ok_ = false;
  T value_{};
  E error_{};
};
}  // namespace solution
#endif  // M07_SOLUTION_RESULT_H_

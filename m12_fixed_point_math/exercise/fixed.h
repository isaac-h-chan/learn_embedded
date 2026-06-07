// fixed.h — Q16.16 Fixed type. Implement the TODOs (mostly inline; SatAdd in fixed.cc).
#ifndef M12_EXERCISE_FIXED_H_
#define M12_EXERCISE_FIXED_H_
#include <cstdint>
namespace exercise {

class Fixed {
 public:
  static constexpr int kFracBits = 16;
  static constexpr int32_t kOne = 1 << kFracBits;

  Fixed() : raw_(0) {}

  static Fixed FromInt(int32_t n) {
    // TODO
    return FromRaw(0);
  }
  static Fixed FromRaw(int32_t raw) {
    Fixed f;
    f.raw_ = raw;
    return f;
  }
  int32_t raw() const { return raw_; }
  double ToDouble() const {
    // TODO
    return 0.0;
  }
  Fixed Add(Fixed o) const {
    // TODO
    return FromRaw(0);
  }
  Fixed Sub(Fixed o) const {
    // TODO
    return FromRaw(0);
  }
  Fixed Mul(Fixed o) const {
    // TODO: (int64(raw_) * o.raw_) >> kFracBits
    return FromRaw(0);
  }
  Fixed Div(Fixed o) const {
    // TODO: guard o.raw_==0 -> FromRaw(0); else (int64(raw_) << kFracBits) / o.raw_
    return FromRaw(0);
  }

 private:
  int32_t raw_;
};

int32_t SatAdd(int32_t a, int32_t b);   // implement in fixed.cc

}  // namespace exercise
#endif  // M12_EXERCISE_FIXED_H_

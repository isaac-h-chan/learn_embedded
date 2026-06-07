// owned_array.h — owns a heap int[]. Complete the special members (see exercise README).
#ifndef M04_EXERCISE_OWNED_ARRAY_H_
#define M04_EXERCISE_OWNED_ARRAY_H_

#include <cstddef>

namespace exercise {

class OwnedArray {
 public:
  explicit OwnedArray(std::size_t size);   // provided
  ~OwnedArray();                            // provided

  // TODO: declare + define these four correctly.
  OwnedArray(const OwnedArray& other);              // deep copy
  OwnedArray& operator=(const OwnedArray& other);   // deep copy assign
  OwnedArray(OwnedArray&& other) noexcept;          // move
  OwnedArray& operator=(OwnedArray&& other) noexcept;  // move assign

  std::size_t size() const { return size_; }
  int  at(std::size_t i) const { return data_[i]; }
  void set(std::size_t i, int v) { data_[i] = v; }

 private:
  std::size_t size_;
  int* data_;
};

}  // namespace exercise

#endif  // M04_EXERCISE_OWNED_ARRAY_H_

#ifndef M04_SOLUTION_OWNED_ARRAY_H_
#define M04_SOLUTION_OWNED_ARRAY_H_
#include <cstddef>
namespace solution {
class OwnedArray {
 public:
  explicit OwnedArray(std::size_t size);
  ~OwnedArray();
  OwnedArray(const OwnedArray& other);
  OwnedArray& operator=(const OwnedArray& other);
  OwnedArray(OwnedArray&& other) noexcept;
  OwnedArray& operator=(OwnedArray&& other) noexcept;
  std::size_t size() const { return size_; }
  int  at(std::size_t i) const { return data_[i]; }
  void set(std::size_t i, int v) { data_[i] = v; }
 private:
  std::size_t size_;
  int* data_;
};
}  // namespace solution
#endif  // M04_SOLUTION_OWNED_ARRAY_H_

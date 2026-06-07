#include "solution/owned_array.h"
#include <utility>
namespace solution {
OwnedArray::OwnedArray(std::size_t size) : size_(size), data_(new int[size]()) {}
OwnedArray::~OwnedArray() { delete[] data_; }
OwnedArray::OwnedArray(const OwnedArray& other)
    : size_(other.size_), data_(new int[other.size_]()) {
  for (std::size_t i = 0; i < size_; ++i) data_[i] = other.data_[i];
}
OwnedArray& OwnedArray::operator=(const OwnedArray& other) {
  OwnedArray tmp(other);                // copy-and-swap: handles self-assign + exceptions
  std::swap(size_, tmp.size_);
  std::swap(data_, tmp.data_);
  return *this;
}
OwnedArray::OwnedArray(OwnedArray&& other) noexcept
    : size_(other.size_), data_(other.data_) {
  other.size_ = 0;
  other.data_ = nullptr;
}
OwnedArray& OwnedArray::operator=(OwnedArray&& other) noexcept {
  if (this != &other) {
    delete[] data_;
    size_ = other.size_;
    data_ = other.data_;
    other.size_ = 0;
    other.data_ = nullptr;
  }
  return *this;
}
}  // namespace solution

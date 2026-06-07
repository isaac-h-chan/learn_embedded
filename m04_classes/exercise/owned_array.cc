#include "exercise/owned_array.h"
#include <utility>

namespace exercise {

OwnedArray::OwnedArray(std::size_t size) : size_(size), data_(new int[size]()) {}

OwnedArray::~OwnedArray() { delete[] data_; }

// TODO: copy constructor — deep copy.
OwnedArray::OwnedArray(const OwnedArray& other) : size_(0), data_(nullptr) {
  // replace this stub with a real deep copy
}

// TODO: copy assignment — deep copy.
OwnedArray& OwnedArray::operator=(const OwnedArray& other) {
  // replace with deep copy (copy-and-swap recommended)
  return *this;
}

// TODO: move constructor — steal + null source.
OwnedArray::OwnedArray(OwnedArray&& other) noexcept : size_(0), data_(nullptr) {
  // replace with a real move
}

// TODO: move assignment.
OwnedArray& OwnedArray::operator=(OwnedArray&& other) noexcept {
  // replace with a real move assign
  return *this;
}

}  // namespace exercise

#include "example/buffer.h"
#include <cstdio>
#include <utility>  // std::swap

namespace example {
namespace {
int g_deep_copies = 0;
int g_moves = 0;
}  // namespace

Buffer::Buffer(std::size_t size) : size_(size), data_(new int[size]()) {
  // new int[size]()  -> the trailing () zero-initializes the array.
}

Buffer::~Buffer() {
  delete[] data_;  // array delete: delete[], NOT delete, for new[]. (Mismatch = UB.)
}

// Deep copy: allocate our OWN array, copy element values over.
Buffer::Buffer(const Buffer& other) : size_(other.size_), data_(new int[other.size_]()) {
  for (std::size_t i = 0; i < size_; ++i) data_[i] = other.data_[i];
  ++g_deep_copies;
  std::printf("[deep copy] of %zu ints\n", size_);
}

// Copy assignment via copy-and-swap: make a temp copy, swap guts, temp cleans up old data.
Buffer& Buffer::operator=(const Buffer& other) {
  Buffer tmp(other);                 // deep copy (logs)
  std::swap(size_, tmp.size_);
  std::swap(data_, tmp.data_);
  return *this;                      // tmp's dtor frees our OLD array
}

// Move: steal the pointer, null the source so its dtor is harmless.
Buffer::Buffer(Buffer&& other) noexcept : size_(other.size_), data_(other.data_) {
  other.size_ = 0;
  other.data_ = nullptr;
  ++g_moves;
  std::printf("[move] %zu ints (no allocation)\n", size_);
}

Buffer& Buffer::operator=(Buffer&& other) noexcept {
  if (this != &other) {
    delete[] data_;              // release ours
    size_ = other.size_;
    data_ = other.data_;         // steal
    other.size_ = 0;
    other.data_ = nullptr;
    ++g_moves;
    std::printf("[move=] %zu ints\n", size_);
  }
  return *this;
}

int Buffer::DeepCopyCount() { return g_deep_copies; }
int Buffer::MoveCount() { return g_moves; }

}  // namespace example

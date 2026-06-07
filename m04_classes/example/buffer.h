// buffer.h — a heap-owning class done RIGHT: deep-copyable AND movable (Rule of 5).
// Logs what happens so you can watch copy vs move. (In real FSW you'd often forbid the heap
// AND forbid copy — but to TEACH the rules we implement them all here.)

#ifndef M04_EXAMPLE_BUFFER_H_
#define M04_EXAMPLE_BUFFER_H_

#include <cstddef>  // std::size_t

namespace example {

class Buffer {
 public:
  // Construct a buffer of `size` ints, all zeroed.
  explicit Buffer(std::size_t size);

  // 1. Destructor — frees the array.
  ~Buffer();

  // 2. Copy constructor — DEEP copy (allocates its own array).
  Buffer(const Buffer& other);

  // 3. Copy assignment — DEEP copy into an existing buffer.
  Buffer& operator=(const Buffer& other);

  // 4. Move constructor — steal other's array, null it out.
  Buffer(Buffer&& other) noexcept;

  // 5. Move assignment — release ours, steal other's.
  Buffer& operator=(Buffer&& other) noexcept;

  std::size_t size() const { return size_; }
  int  at(std::size_t i) const { return data_[i]; }
  void set(std::size_t i, int v) { data_[i] = v; }

  // For the demo: how many deep copies have happened program-wide.
  static int DeepCopyCount();
  static int MoveCount();

 private:
  std::size_t size_;
  int* data_;
};

}  // namespace example

#endif  // M04_EXAMPLE_BUFFER_H_

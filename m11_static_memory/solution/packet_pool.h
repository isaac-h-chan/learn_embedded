#ifndef M11_SOLUTION_PACKET_POOL_H_
#define M11_SOLUTION_PACKET_POOL_H_
#include <cstddef>
#include <cstdint>
namespace solution {
struct Packet {
  uint16_t apid;
  uint16_t length;
  uint8_t  payload[16];
};
template <std::size_t N>
class PacketPool {
 public:
  PacketPool() { for (std::size_t i = 0; i < N; ++i) in_use_[i] = false; }
  Packet* Acquire() {
    for (std::size_t i = 0; i < N; ++i) {
      if (!in_use_[i]) { in_use_[i] = true; ++used_; return &slots_[i]; }
    }
    return nullptr;
  }
  void Release(Packet* p) {
    const std::size_t i = static_cast<std::size_t>(p - slots_);
    if (i < N && in_use_[i]) { in_use_[i] = false; --used_; }
  }
  std::size_t used() const { return used_; }
  std::size_t capacity() const { return N; }
 private:
  Packet slots_[N];
  bool in_use_[N];
  std::size_t used_ = 0;
};
}  // namespace solution
#endif  // M11_SOLUTION_PACKET_POOL_H_

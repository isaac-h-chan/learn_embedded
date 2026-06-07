// packet_pool.h — pool of telemetry packets. Implement the TODOs.
#ifndef M11_EXERCISE_PACKET_POOL_H_
#define M11_EXERCISE_PACKET_POOL_H_
#include <cstddef>
#include <cstdint>
namespace exercise {

struct Packet {
  uint16_t apid;        // application process id
  uint16_t length;
  uint8_t  payload[16];
};

template <std::size_t N>
class PacketPool {
 public:
  PacketPool() {
    // TODO: initialize all slots as free (in_use_[i] = false).
  }
  Packet* Acquire() {
    // TODO: find a free slot, mark used, ++used_, return &slots_[i]; else nullptr.
    return nullptr;
  }
  void Release(Packet* p) {
    // TODO: compute index = p - slots_; if valid + in use, mark free, --used_.
  }
  std::size_t used() const { return used_; }
  std::size_t capacity() const { return N; }
 private:
  Packet slots_[N];
  bool in_use_[N];
  std::size_t used_ = 0;
};

}  // namespace exercise
#endif  // M11_EXERCISE_PACKET_POOL_H_

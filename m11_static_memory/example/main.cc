#include <cstdio>
#include "example/pool.h"

struct Packet { int id; };

int main() {
  example::Pool<Packet, 3> pool;
  Packet* a = pool.Acquire();
  Packet* b = pool.Acquire();
  a->id = 1; b->id = 2;
  std::printf("acquired 2, used=%zu/%zu\n", pool.used(), pool.capacity());
  Packet* c = pool.Acquire();
  Packet* d = pool.Acquire();   // exhausted -> nullptr
  std::printf("c=%p d=%p (d should be null), used=%zu\n",
              (void*)c, (void*)d, pool.used());
  pool.Release(a);
  Packet* e = pool.Acquire();   // reuses the freed slot
  std::printf("after release+acquire, used=%zu, e non-null=%d\n",
              pool.used(), e != nullptr);
  return 0;
}

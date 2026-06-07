#include <cstdio>
#include <memory>
#include <utility>
#include "example/sensor.h"

using example::Sensor;
using example::SensorRegistry;

int main() {
  std::puts("unique_ptr ownership + auto-delete:");
  {
    auto p = std::make_unique<Sensor>(1);
    std::printf("  live = %d\n", Sensor::LiveCount());
    // auto q = p;        // <- UNCOMMENT: compile error. unique_ptr can't be copied.
    auto moved = std::move(p);     // OK: ownership transfers; p now empty
    std::printf("  after move, p is %s\n", p ? "non-null" : "null");
  }  // moved goes out of scope -> Sensor 1 dtor fires here, automatically
  std::printf("  live after scope = %d\n\n", Sensor::LiveCount());

  std::puts("registry owns sensors, Find() borrows:");
  {
    SensorRegistry reg;
    reg.Add(std::make_unique<Sensor>(10));
    reg.Add(std::make_unique<Sensor>(20));
    Sensor* borrowed = reg.Find(20);          // raw pointer = borrow, do NOT delete
    std::printf("  found id = %d, count = %zu\n", borrowed->id(), reg.Count());
  }  // reg dtor -> all owned sensors destroyed exactly once
  std::printf("  live after registry gone = %d\n\n", Sensor::LiveCount());

  std::puts("shared_ptr refcount:");
  {
    auto a = std::make_shared<int>(99);
    std::printf("  use_count = %ld\n", a.use_count());  // 1
    auto b = a;                                          // copy OK
    std::printf("  use_count after copy = %ld\n", a.use_count());  // 2
  }
  return 0;
}

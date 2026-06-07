#include "example/sensor.h"
#include <cstdio>

namespace example {
namespace { int g_live = 0; }

Sensor::Sensor(int id) : id_(id) { ++g_live; std::printf("  Sensor %d ctor\n", id_); }
Sensor::~Sensor() { --g_live; std::printf("  Sensor %d dtor\n", id_); }
int Sensor::LiveCount() { return g_live; }

void SensorRegistry::Add(std::unique_ptr<Sensor> s) {
  sensors_.push_back(std::move(s));  // move the unique_ptr into the vector
}

Sensor* SensorRegistry::Find(int id) const {
  for (const auto& s : sensors_) {
    if (s->id() == id) return s.get();  // .get() = borrow the raw pointer, keep ownership
  }
  return nullptr;
}

}  // namespace example

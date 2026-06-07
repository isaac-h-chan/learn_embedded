// sensor.h — a logging type + a registry that OWNS sensors via unique_ptr.
#ifndef M05_EXAMPLE_SENSOR_H_
#define M05_EXAMPLE_SENSOR_H_

#include <memory>
#include <vector>

namespace example {

// Logs its own construction/destruction so you can watch unique_ptr auto-delete.
class Sensor {
 public:
  explicit Sensor(int id);
  ~Sensor();
  int id() const { return id_; }
  static int LiveCount();
 private:
  int id_;
};

// Owns sensors. Adding transfers ownership in (unique_ptr by value + move).
// Lookup returns a NON-OWNING raw pointer (a borrow) — caller must not delete it.
class SensorRegistry {
 public:
  void Add(std::unique_ptr<Sensor> s);   // takes ownership
  Sensor* Find(int id) const;            // borrow; nullptr if absent
  std::size_t Count() const { return sensors_.size(); }
 private:
  std::vector<std::unique_ptr<Sensor>> sensors_;
};

}  // namespace example

#endif  // M05_EXAMPLE_SENSOR_H_

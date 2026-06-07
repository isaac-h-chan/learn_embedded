// scoped_resource.h — a tiny RAII type that logs its lifetime so you can SEE destruction.
#ifndef M03_EXAMPLE_SCOPED_RESOURCE_H_
#define M03_EXAMPLE_SCOPED_RESOURCE_H_

namespace example {

// Acquires (logs "acquire <id>") in ctor, releases (logs "release <id>") in dtor.
// Also keeps a global count of how many are currently alive, so tests can verify balance.
class ScopedResource {
 public:
  explicit ScopedResource(int id);
  ~ScopedResource();

  int id() const { return id_; }

  // How many ScopedResource objects are alive right now. Should return to 0.
  static int LiveCount();

 private:
  int id_;
};

}  // namespace example

#endif  // M03_EXAMPLE_SCOPED_RESOURCE_H_

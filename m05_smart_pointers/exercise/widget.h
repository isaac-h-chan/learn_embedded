// widget.h — implement WidgetRegistry's methods (see exercise README).
#ifndef M05_EXERCISE_WIDGET_H_
#define M05_EXERCISE_WIDGET_H_

#include <cstddef>
#include <memory>
#include <vector>

namespace exercise {

class Widget {
 public:
  explicit Widget(int id);
  ~Widget();
  int id() const { return id_; }
  static int LiveCount();   // for the test to verify no leaks
 private:
  int id_;
};

class WidgetRegistry {
 public:
  void Add(std::unique_ptr<Widget> w);   // TODO
  Widget* Find(int id) const;            // TODO (borrow; nullptr if absent)
  bool Remove(int id);                   // TODO (free it; true if found)
  std::size_t Count() const;             // TODO
 private:
  std::vector<std::unique_ptr<Widget>> widgets_;
};

}  // namespace exercise

#endif  // M05_EXERCISE_WIDGET_H_

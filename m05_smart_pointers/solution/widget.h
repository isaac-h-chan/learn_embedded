#ifndef M05_SOLUTION_WIDGET_H_
#define M05_SOLUTION_WIDGET_H_
#include <cstddef>
#include <memory>
#include <vector>
namespace solution {
class Widget {
 public:
  explicit Widget(int id);
  ~Widget();
  int id() const { return id_; }
  static int LiveCount();
 private:
  int id_;
};
class WidgetRegistry {
 public:
  void Add(std::unique_ptr<Widget> w);
  Widget* Find(int id) const;
  bool Remove(int id);
  std::size_t Count() const;
 private:
  std::vector<std::unique_ptr<Widget>> widgets_;
};
}  // namespace solution
#endif  // M05_SOLUTION_WIDGET_H_

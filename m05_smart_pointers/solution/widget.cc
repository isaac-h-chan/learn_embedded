#include "solution/widget.h"
#include <utility>
namespace solution {
namespace { int g_live = 0; }
Widget::Widget(int id) : id_(id) { ++g_live; }
Widget::~Widget() { --g_live; }
int Widget::LiveCount() { return g_live; }

void WidgetRegistry::Add(std::unique_ptr<Widget> w) {
  widgets_.push_back(std::move(w));
}
Widget* WidgetRegistry::Find(int id) const {
  for (const auto& w : widgets_) {
    if (w->id() == id) return w.get();
  }
  return nullptr;
}
bool WidgetRegistry::Remove(int id) {
  for (auto it = widgets_.begin(); it != widgets_.end(); ++it) {
    if ((*it)->id() == id) {
      widgets_.erase(it);  // frees the Widget (unique_ptr destroyed)
      return true;
    }
  }
  return false;
}
std::size_t WidgetRegistry::Count() const { return widgets_.size(); }
}  // namespace solution

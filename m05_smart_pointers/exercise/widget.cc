#include "exercise/widget.h"
#include <utility>

namespace exercise {
namespace { int g_live = 0; }

Widget::Widget(int id) : id_(id) { ++g_live; }
Widget::~Widget() { --g_live; }
int Widget::LiveCount() { return g_live; }

void WidgetRegistry::Add(std::unique_ptr<Widget> w) {
  // TODO: move w into widgets_.
}

Widget* WidgetRegistry::Find(int id) const {
  // TODO: scan widgets_, return raw pointer (.get()) on match, else nullptr.
  return nullptr;
}

bool WidgetRegistry::Remove(int id) {
  // TODO: find + erase from widgets_ (this frees the Widget). Return true if removed.
  return false;
}

std::size_t WidgetRegistry::Count() const {
  // TODO
  return 0;
}

}  // namespace exercise

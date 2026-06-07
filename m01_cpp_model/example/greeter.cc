// greeter.cc — DEFINITIONS. This is its own translation unit. It is compiled WITHOUT
// any knowledge of main.cc. The only thing the two share is greeter.h.

#include "example/greeter.h"

#include <cctype>  // std::tolower

namespace example {

std::string Greeting(const std::string& name) {
  return "Hello, " + name + ", welcome to flight software.";
}

int CountVowels(const std::string& text) {
  int count = 0;
  for (char c : text) {                 // range-based for loop (m06 covers these)
    switch (std::tolower(c)) {
      case 'a': case 'e': case 'i': case 'o': case 'u':
        ++count;
        break;
      default:
        break;
    }
  }
  return count;
}

}  // namespace example

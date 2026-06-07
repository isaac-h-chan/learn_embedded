// greeter.h — DECLARATIONS only. The interface shared between TUs.

#ifndef M01_EXAMPLE_GREETER_H_
#define M01_EXAMPLE_GREETER_H_

#include <string>  // we use std::string in the declarations below

namespace example {

// Declaration: "a function Greeting(name) -> string exists somewhere."
// No body here — the definition lives in greeter.cc.
std::string Greeting(const std::string& name);

// Declaration of a function that counts vowels. Definition in greeter.cc.
int CountVowels(const std::string& text);

}  // namespace example

#endif  // M01_EXAMPLE_GREETER_H_

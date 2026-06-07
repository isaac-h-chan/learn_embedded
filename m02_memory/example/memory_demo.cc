// memory_demo.cc — runnable tour of stack/heap, pointers, references, const.
// Read top to bottom. Run it: bazel run //example:memory_demo

#include <cstdio>

namespace {

// Pass by value: gets a COPY. Caller's variable is untouched.
void TryToDoubleByValue(int n) { n *= 2; }

// Pass by reference: an alias for the caller's variable. Modifies it.
void DoubleByReference(int& n) { n *= 2; }

// Pass by pointer: caller must pass an address (&x). Can be null, so we check.
void DoubleByPointer(int* n) {
  if (n == nullptr) return;  // defensive — FSW habit
  *n *= 2;
}

// const reference: no copy of the (possibly large) argument, and we promise not to modify.
void PrintLabeled(const char* label, const int& value) {
  std::printf("%s = %d\n", label, value);
}

}  // namespace

int main() {
  // --- stack ---
  int a = 10;                 // lives on the stack, auto-cleaned at end of main
  PrintLabeled("a (start)", a);

  TryToDoubleByValue(a);
  PrintLabeled("a after by-value (unchanged)", a);   // still 10 — it got a copy

  DoubleByReference(a);
  PrintLabeled("a after by-reference", a);            // 20

  DoubleByPointer(&a);                                // pass the ADDRESS of a
  PrintLabeled("a after by-pointer", a);              // 40

  DoubleByPointer(nullptr);                           // safe: function checks for null

  // --- pointers & references mechanics ---
  int x = 42;
  int* p = &x;       // p holds address of x
  int& r = x;        // r is another name for x
  std::printf("x=%d  *p=%d  r=%d\n", x, *p, r);  // all 42
  *p = 100;          // write through pointer
  std::printf("after *p=100 -> x=%d  r=%d\n", x, r);  // both 100

  // --- const ---
  const int limit = 255;
  // limit = 0;       // <- uncomment: compiler ERROR. const is enforced.
  PrintLabeled("limit", limit);

  // --- heap (the thing FSW avoids after init; shown so you know it) ---
  int* heap = new int(7);     // allocate one int on the heap
  std::printf("heap value = %d\n", *heap);
  delete heap;                // MUST free it. Forgetting = leak.
  heap = nullptr;             // good habit: null after delete to avoid dangling use

  return 0;
}

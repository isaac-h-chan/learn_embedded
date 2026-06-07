# M02 — Memory: stack, heap, pointers, references, `const`

> **Goal:** Build an accurate mental model of where C++ data lives and how you refer to it.
> This is the single biggest conceptual jump from Java. Get it right and pointers stop being
> scary.

In Java, *every object is a reference on the heap*, the GC cleans up, and you never think
about addresses. C++ hands you the raw machinery. For flight software that control is the
whole point: you decide exactly where every byte lives and when it goes away.

---

## 1. Where data lives: stack vs heap

```cpp
void f() {
  int a = 5;              // STACK. Lives until f() returns. Free. Automatic cleanup.
  int* p = new int(5);    // HEAP. Lives until YOU `delete p`. You own its lifetime.
  delete p;               // ...or it leaks.
}
```

- **Stack**: a region that grows/shrinks as functions are called/return. Local variables go
  here by default. Allocation is "free" (just moves a pointer). Automatically reclaimed when
  the variable's scope ends. Limited in size (often a few KB–MB; *tiny* on embedded).
- **Heap** (a.k.a. "free store"): a big pool you request memory from explicitly (`new`) and
  must return explicitly (`delete`). Flexible, but slow-ish, fragmentable, and **you** manage
  the lifetime.

> **FSW reality check:** flight software frequently **bans `new`/`delete` after init.** The
> heap is nondeterministic (allocation time varies; fragmentation can fail unpredictably). So
> in practice you'll lean *hard* on the stack and on static/preallocated memory (m11). We
> teach `new`/`delete` so you understand them — and then m03/m05 show you the safer patterns.

> **`>> COMPREHENSIVE`** — There are actually more storage durations: *static* (globals,
> `static` locals — exist for the whole program, in a fixed location), *thread-local*, and
> *automatic* (stack). On embedded, the linker script (m09) maps each to a physical memory
> region: `.data`, `.bss`, `.stack`, etc. Knowing which of your variables lands in which
> section is a real FSW skill — a too-big stack array silently overflows into other memory.

---

## 2. Pointers

A **pointer** is a variable whose value is a memory address.

```cpp
int x = 42;
int* p = &x;     // & = "address of". p now holds the address of x.
                 // p's TYPE is int* ("pointer to int").

int y = *p;      // * = "dereference". Go to the address in p, read the int there. y == 42.
*p = 99;         // write through the pointer. Now x == 99 too (p points AT x).

p = nullptr;     // a pointer to nothing. Dereferencing nullptr = crash. ALWAYS check/init.
```

Mental model: a pointer is a *labeled arrow* to a box somewhere in memory. `*p` follows the
arrow. `&x` makes an arrow to `x`.

Coming from Java: a Java reference is *like* a pointer (it refers to a heap object) but you
can't do address math, can't get a null-deref'able raw address, and never `delete`. A C++ raw
pointer is more powerful and more dangerous.

---

## 3. References — pointers' safer cousin

A **reference** is an *alias*: another name for an existing variable.

```cpp
int x = 10;
int& r = x;     // r is now ANOTHER NAME for x. Not a copy.
r = 20;         // changes x. x == 20.
```

Differences from pointers:
- A reference **must** bind to something on creation (no "null reference"). Safer.
- It **can't be reseated** to refer to something else later.
- No `*`/`&` gymnastics to use it — you use it like the original variable.

**The killer use: function parameters.** This is where you'll use references daily.

```cpp
void DoubleIt(int& n)  { n *= 2; }     // takes a reference -> can modify caller's variable
void Print(const std::string& s);      // const ref -> NO COPY, and promises not to modify
```

`const std::string& s` is the FSW/C++ workhorse parameter: pass big objects *without copying*
them (fast, no allocation) while *promising* you won't change them. You saw it in m01's
`Greeting(const std::string& name)`. Now you know why.

> **`>> COMPREHENSIVE`** — Pass-by-value copies. Pass-by-`const&` avoids the copy and forbids
> mutation. Pass-by-`&` (non-const) is an *out-parameter* (you intend to modify it) — FSW
> code often prefers explicit out-params over return values for big results, partly to avoid
> hidden allocations. There's also pass-by-pointer (`T*`), used when the argument is optional
> (can be `nullptr`) or when an out-param's "modifiability" should be visible at the call site
> as `&arg`. Different teams have different conventions — learn yours.

---

## 4. `const` — your most-used keyword

`const` means "this cannot be modified [through this name]." It's a compile-time promise the
compiler enforces. Read declarations **right to left**:

```cpp
const int n = 5;           // n: a const int. Can't reassign n.

int* p;                    // pointer to int
const int* p;              // pointer to CONST int   — can't change *p; CAN change p
int* const p;              // CONST pointer to int   — can change *p; can't change p
const int* const p;        // const pointer to const int — can't change either
```

Why FSW loves `const`: it encodes intent the compiler checks, catches accidental mutation
(huge in safety-critical code), and lets the optimizer reason about your code. **Default to
`const`** — make things mutable only when they must be. (MISRA/JPL standards push this hard.)

---

## 5. The classic bugs (you WILL hit these)

| Bug | What happens | Guardrail |
|-----|--------------|-----------|
| **Dangling pointer** | Pointer to memory that's been freed/gone out of scope. Use → UB. | Don't return addresses of locals; null after delete. |
| **Memory leak** | `new` without matching `delete`. Memory never reclaimed. | RAII / smart pointers (m03, m05). |
| **Double free** | `delete` the same pointer twice. Corruption/crash. | RAII / `unique_ptr`. |
| **Null deref** | `*p` when `p == nullptr`. Crash. | Init pointers; check before use. |
| **Uninitialized read** | Read a variable before assigning it. Garbage / UB. | Always initialize. `-Wall` helps. |

"UB" = **undefined behavior**: the standard says anything may happen — crash, wrong answer,
or *appear to work* until it doesn't on the flight CPU. FSW spends enormous effort avoiding
UB. m03 (RAII) and m05 (smart pointers) are largely about making these bugs *structurally
impossible* rather than relying on you to remember.

---

## 6. Worked example

`example/` demonstrates each concept with runnable code and comments. Read `memory_demo.cc`
top to bottom, then:

```bash
cd m02_memory
bazel run  //example:memory_demo
bazel test //example:swap_test
```

The example includes a `Swap(int&, int&)` (references) and a pointer-based version so you
feel the difference.

---

## 7. Your exercise

`exercise/` asks you to implement small functions exercising pointers, references, and const
correctly — including one that must **not** leak. Tests check behavior; comments guide you.
Details in `exercise/README.md`.

---

## Checklist before m03

- [ ] I can explain stack vs heap and which one FSW prefers, and why.
- [ ] I can read/write `*p` and `&x` and say what each does.
- [ ] I know the difference between a pointer and a reference.
- [ ] I can pass a big object by `const&` and explain why.
- [ ] I can read `const int*` vs `int* const`.
- [ ] I can name 3 classic memory bugs and what prevents them.

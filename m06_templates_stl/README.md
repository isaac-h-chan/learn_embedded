# M06 — Templates, generic programming, and the STL (and what FSW avoids)

> **Goal:** Read and write templates, use the core STL containers/algorithms, and know
> *exactly which STL features flight software avoids and why*. Templates are how C++ does
> "generics"; the STL is the standard toolbox — but in FSW the toolbox is curated.

Java has generics (`List<T>`) erased at runtime. C++ templates are different: they're
**compile-time code generation**. The compiler stamps out a fresh, fully-typed copy of your
code for each type you use it with. More powerful, zero runtime cost — and the source of
C++'s famously long error messages.

---

## 1. Function templates

```cpp
template <typename T>
T Max(T a, T b) {
  return (a > b) ? a : b;
}

int    m = Max(3, 7);        // compiler generates Max<int>
double d = Max(2.5, 1.5);    // and a separate Max<double>
```

`template <typename T>` says "T is a placeholder type." When you call `Max(3, 7)`, the
compiler *instantiates* `Max<int>` — real code, type-checked, as if you'd written it by hand.
Call it with `double`, it stamps out another. This is "monomorphization."

Consequences:
- **Zero runtime overhead** — each instantiation is as fast as hand-written code. (Great for
  FSW: generic *and* deterministic.)
- **Templates live in headers.** Because the compiler needs the full body to instantiate at
  each call site, template definitions go in `.h`, not `.cc`. (Exception to m01's "definitions
  in .cc" rule — templates are special.)
- **Errors are verbose.** A type mismatch deep in a template prints a wall of text. Read from
  the *top* — the first error usually names your actual mistake.

---

## 2. Class templates

```cpp
template <typename T, std::size_t N>
class FixedArray {           // a fixed-capacity array, size known at COMPILE time
 public:
  T& operator[](std::size_t i) { return data_[i]; }
  std::size_t size() const { return N; }
 private:
  T data_[N];                // N is a compile-time constant
};

FixedArray<int, 8> a;        // an array of 8 ints, no heap, size baked in
```

This pattern — **fixed capacity chosen at compile time, no heap** — is *huge* in FSW. It's
exactly what `std::array<T, N>` is (see below), and the basis for the static containers in m11.

> **`>> COMPREHENSIVE`** — Template parameters can be types (`typename T`), non-type values
> (`std::size_t N` above), or other templates. Later topics: template specialization, variadic
> templates (`typename... Args`), `if constexpr`, concepts (C++20) for readable constraints,
> and SFINAE (the old, arcane way to constrain templates). You can write a lot of FSW code
> with just basic function/class templates; the advanced stuff is for library authors.

---

## 3. The STL: containers, iterators, algorithms

The Standard Template Library gives you containers and algorithms. The big ones:

| Container | What | Heap? |
|-----------|------|-------|
| `std::array<T, N>` | fixed-size array, size at compile time | **No** — on the stack/inline |
| `std::vector<T>` | dynamic, growable array | **Yes** — heap, reallocates |
| `std::string` | dynamic text | Usually heap |
| `std::map` / `std::unordered_map` | key→value | Heap (node-based / buckets) |
| `std::span<T>` (C++20) | non-owning view over contiguous data | No (just ptr+size) |

**Iterators** are the glue — generalized pointers that walk a container:
```cpp
for (auto it = v.begin(); it != v.end(); ++it) { /* *it */ }
for (int x : v) { /* range-based for: cleaner, same thing */ }
```

**Algorithms** in `<algorithm>` operate on iterator ranges — `std::sort`, `std::find`,
`std::accumulate` (in `<numeric>`), `std::count_if`, etc. Prefer these over hand-written loops:
they're correct, optimized, and express intent.

```cpp
std::array<int, 5> a = {5, 3, 1, 4, 2};
std::sort(a.begin(), a.end());                 // {1,2,3,4,5}
auto it = std::find(a.begin(), a.end(), 3);    // points at the 3
```

---

## 4. Which STL bits FSW avoids — and what to use instead

This is the part a generic C++ course won't tell you. The rule of thumb: **anything that
allocates from the heap or has unbounded/variable timing is suspect in flight code.**

| Avoid (in flight hot path) | Why | Use instead |
|----------------------------|-----|-------------|
| `std::vector`, `std::string` | heap allocation, reallocation, unbounded growth | `std::array<T,N>`, fixed-capacity ring buffer (m10/m11), fixed-size char buffers |
| `std::map`, `unordered_map`, `list` | node-based heap allocation; cache-unfriendly | sorted `std::array` + binary search, or a fixed-slot table |
| Exceptions / `std::stdexcept` | banned in most FSW; nondeterministic unwinding | error codes / `expected` (m07) |
| `<iostream>` (`std::cout`) | heavy, allocates, locale machinery, slow | `printf`-family, or a custom logging sink |
| `std::function` | may heap-allocate, indirect call | plain function pointers, templates, or a fixed-size callable |
| `std::shared_ptr` (mostly) | atomics, control-block alloc (m05) | `unique_ptr` at init, or static storage |

**Still fine and widely used in FSW:** `std::array`, `std::span`, most `<algorithm>` functions
*when applied to fixed-size storage*, `std::optional`, integer/`<cstdint>` types,
`std::numeric_limits`. The skill is knowing the line.

> **`>> COMPREHENSIVE`** — Many shops use a *curated subset* or an in-house replacement library
> (e.g. NASA's **F´/fprime** has its own containers; Google-style embedded uses ETL —
> "Embedded Template Library" — which mirrors the STL API with fixed-capacity, no-heap
> containers like `etl::vector<T, N>`). Worth exploring later: the **EASTL** and **ETL**
> projects show what "STL without the heap" looks like. Your team almost certainly has a
> preferred container set — find it early and learn it.

---

## 5. Worked example

`example/` shows:
- a function template (`Clamp<T>`) and a class template (`Stack<T, N>` — fixed-capacity, no
  heap — a real FSW-style container),
- STL algorithms over a `std::array`,
- a comment block contrasting `std::array` (FSW-friendly) vs `std::vector` (heap).

```bash
cd m06_templates_stl
bazel run  //example:stl_demo
bazel test //example:stack_test
```

The `Stack<T, N>` is the star: study how a template + fixed array gives you a reusable,
heap-free, deterministic container. You'll build a sibling in the exercise.

---

## 6. Your exercise

`exercise/` has you implement `RingBuffer<T, N>` — a fixed-capacity circular FIFO queue, no
heap, template over element type and capacity. This is one of the most common FSW data
structures (sensor sample buffers, command queues, telemetry). Tests cover push/pop, full/
empty, and wrap-around. Details in `exercise/README.md`. Reference in `solution/`.

(We revisit the ring buffer in m10 in a *concurrency-safe* form for ISRs. Here it's the
single-threaded version — get the mechanics first.)

---

## Checklist before m07

- [ ] I can write a function template and a class template.
- [ ] I know templates are compile-time code generation (and live in headers).
- [ ] I can use `std::array`, range-based for, and 2-3 `<algorithm>` functions.
- [ ] I can name which STL features FSW avoids and the heap/timing reason for each.
- [ ] I know `std::array` (no heap) vs `std::vector` (heap) and which FSW prefers.
- [ ] I built a fixed-capacity, no-heap container with a template.

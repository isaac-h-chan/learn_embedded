# M03 — RAII & ownership (the single most important C++ idea)

> **Goal:** Understand RAII — Resource Acquisition Is Initialization — and the ownership model
> it enables. Once this clicks, whole categories of bugs from m02 become *structurally
> impossible*. This is the idea that makes C++ safe enough to fly.

In Java the GC eventually frees memory and you use `try/finally` for other resources. C++ has
no GC — but it has something more powerful and more deterministic: **destructors that run at a
known time.** RAII is the discipline built on that.

---

## 1. The core mechanic: deterministic destruction

When a stack object goes out of scope, C++ **guarantees** its destructor runs — immediately,
predictably, even if an early `return` or (where allowed) an exception unwinds the stack.

```cpp
class Greeter {
 public:
  Greeter()  { std::puts("acquire");  }   // constructor — runs when object is created
  ~Greeter() { std::puts("release");  }   // DESTRUCTOR — runs when object is destroyed
};

void f() {
  Greeter g;        // prints "acquire"
  // ... do work ...
}                   // g goes out of scope HERE -> prints "release". Guaranteed.
```

That guarantee is the whole trick. "release" runs deterministically at the closing brace. No
GC, no `finally`, no remembering to clean up.

> **FSW angle:** *deterministic* is the magic word. The destructor runs at a time you can
> point to in the source. For hard-real-time flight code, "cleanup happens at a knowable
> instant" is exactly what you need — unlike a GC that runs "sometime." This is a big reason
> C++ (not Java) flies.

---

## 2. RAII: tie a resource's lifetime to an object's lifetime

**The pattern:** acquire a resource (memory, a file, a lock, a hardware peripheral) in a
**constructor**, release it in the **destructor**. Then put that object on the stack. Now the
resource is released *automatically and exactly once* when the object's scope ends — no matter
how you leave the scope.

```cpp
// Owns a heap int and frees it automatically. (A teaching toy — real code uses
// std::unique_ptr from m05, which IS exactly this pattern, prebuilt.)
class IntBox {
 public:
  explicit IntBox(int v) : ptr_(new int(v)) {}   // ACQUIRE in ctor
  ~IntBox()                { delete ptr_; }        // RELEASE in dtor — guaranteed
  int  get() const         { return *ptr_; }
 private:
  int* ptr_;
};

void use() {
  IntBox b(42);          // new'd here
  // ... no matter how we exit (return, throw)...
}                        // ...delete happens here, automatically. No leak possible.
```

Compare to m02's raw `new`/`delete`: there, *you* had to remember `delete`, and an early
`return` between `new` and `delete` leaked. RAII makes the leak *impossible* — the compiler
inserts the cleanup for you at every exit path.

This is THE answer to m02's bug table. Leak, double-free, dangling — RAII structurally
prevents them by making "who frees this, and when" a property of a type, not your memory.

---

## 3. Ownership: who is responsible for cleanup?

A resource should have **exactly one owner** — the object responsible for releasing it.
"Ownership" is the central design question in C++:

- *Who owns this memory/handle?*
- *When does ownership transfer?*
- *Who is allowed to just look (borrow) without owning?*

RAII gives ownership a home: the owning object's destructor *is* the cleanup. The rules you'll
internalize:

- **One owner** frees the resource (in its destructor).
- **Borrowers** get a reference or raw pointer and must **not** free it, and must not outlive
  the owner.
- **Transferring** ownership = *move* (m04). **Sharing** = reference counting (m05's
  `shared_ptr`) — used sparingly in FSW.

> **`>> COMPREHENSIVE`** — This is the same idea Rust enforces at compile time with its borrow
> checker. C++ makes it a *convention* you uphold (with tools like `unique_ptr` to help). FSW
> coding standards encode ownership rules explicitly: e.g. "raw pointers are non-owning
> borrows; ownership is expressed only via `unique_ptr` / value types." Learning to *read*
> ownership from a function signature is a senior-level skill — start now: `const T&` = "I
> borrow, won't change," `T*` = "I borrow, might be null," `unique_ptr<T>` by value = "I take
> ownership."

---

## 4. The danger RAII guards: every early exit

```cpp
// WITHOUT RAII — leaks on the early return:
void bad(bool fail) {
  int* p = new int(5);
  if (fail) return;        // <-- LEAK. delete never runs.
  delete p;
}

// WITH RAII — cannot leak:
void good(bool fail) {
  IntBox p(5);
  if (fail) return;        // dtor still runs -> freed. No leak.
}                          // dtor runs here otherwise. Either way: freed exactly once.
```

Multiply `bad` across a 500k-line codebase with many return paths and you see why FSW reviews
reject raw `new`/`delete` in function bodies. RAII isn't a nicety; it's how the code stays
correct under the dozens of exit paths real functions have.

---

## 5. Worked example

`example/scoped_resource.{h,cc}` implements a small RAII type that logs acquire/release so you
can *watch* destruction order. `main.cc` exercises scopes, early returns, and nesting.

```bash
cd m03_raii
bazel run  //example:raii_demo
bazel test //example:scoped_resource_test
```

Watch the output: objects are destroyed in **reverse order** of construction (stack
discipline — last-in, first-out), and the destructor fires at the `}` even when you `return`
early. That reverse order matters when one resource depends on another.

---

## 6. Your exercise

`exercise/` has you build a `FileHandleSim` RAII type: a fake "file" that's "opened" in the
ctor and must be "closed" exactly once in the dtor. Tests count opens/closes via a static
counter and verify no leaks across early returns and nested scopes. Details in
`exercise/README.md`. Reference in `solution/`.

This *is* m05's `unique_ptr` in miniature — building it by hand makes the real thing obvious.

---

## Checklist before m04

- [ ] I can explain why a destructor running deterministically matters for FSW.
- [ ] I can write a class that acquires in the ctor and releases in the dtor.
- [ ] I can explain how RAII makes leaks/double-frees impossible across early returns.
- [ ] I can read ownership intent from a function signature (`const&` vs `T*` vs by-value).
- [ ] I know objects destruct in reverse construction order.

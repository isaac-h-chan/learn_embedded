# M04 — Classes deep: constructors, rule of 0/3/5, copy vs move

> **Goal:** Master how C++ objects are constructed, copied, moved, and destroyed — the
> "special member functions." This is where C++ diverges hardest from Java and where subtle
> FSW bugs (accidental deep copies, double-frees) live.

You used a class in m03. Now we go deep on the lifecycle. Java gave you constructors and a GC.
C++ gives you **six** special functions the compiler may generate, and controlling them is how
you express ownership precisely.

---

## 1. The class anatomy refresher

```cpp
class Battery {
 public:                          // accessible to everyone
  explicit Battery(double volts); // constructor
  double volts() const;           // const method: promises not to modify the object
  void Charge(double amount);     // non-const method: may modify

 private:                         // only this class's methods can touch these
  double volts_;                  // trailing underscore = common convention for members
};
```

- `public` / `private` — access control (like Java, but `private` by default in `class`).
- `const` after a method = "calling this won't modify the object." Mark every method that
  doesn't mutate as `const`. FSW standards require it; it's also self-documenting.
- `explicit` on a single-arg constructor stops surprising implicit conversions. **Always**
  put `explicit` on single-arg ctors unless you deliberately want the conversion.

> **`>> COMPREHENSIVE`** — `struct` vs `class` in C++ differ *only* in default access (`struct`
> = public, `class` = private). Convention: `struct` for passive data bags (m01's `Vec2`),
> `class` for things with invariants/behavior. Also worth a later look: member initializer
> lists vs in-body assignment, delegating constructors, `default` member initializers, and
> why initialization order follows *declaration* order (not the order in your init list — a
> classic gotcha and a `-Wreorder` warning).

---

## 2. Construction: initializer lists

Initialize members in the constructor's **initializer list**, not by assignment in the body:

```cpp
Battery::Battery(double volts) : volts_(volts) {}   // GOOD: initializes volts_ directly
// vs
Battery::Battery(double volts) { volts_ = volts; }  // assigns AFTER default-init: wasteful,
                                                    // and impossible for const/reference members
```

`const` members and reference members **must** use the init list — they can't be assigned
after the fact. Make the init list your default.

---

## 3. The six special member functions

The compiler can auto-generate these for your class:

| # | Function | When it runs |
|---|----------|--------------|
| 1 | **Default constructor** `T()` | making an object with no args |
| 2 | **Destructor** `~T()` | object dies (m03) |
| 3 | **Copy constructor** `T(const T&)` | making a new object *from* an existing one |
| 4 | **Copy assignment** `operator=(const T&)` | assigning to an *existing* object |
| 5 | **Move constructor** `T(T&&)` | constructing from a *temporary*/`std::move`d object |
| 6 | **Move assignment** `operator=(T&&)` | move-assigning to an existing object |

For a class with only simple members (ints, doubles, other well-behaved objects), the
compiler-generated versions are correct. The trouble starts when your class **owns a
resource** (a raw pointer, a handle).

---

## 4. The problem copies cause for owners

Recall m03's `IntBox` owning a `new`'d int. What does the *default* copy do?

```cpp
IntBox a(42);
IntBox b = a;     // default copy: copies the POINTER value. Now a.ptr_ == b.ptr_.
                  // Both point at the SAME heap int!
// ...at scope end: a's dtor deletes it, THEN b's dtor deletes the SAME pointer.
//    -> DOUBLE FREE. Corruption. Crash. A flight-killer.
```

The default copy is a **shallow copy** — it duplicates the pointer, not the thing it points
to. Two owners, one resource, two `delete`s. This is *the* motivating bug.

Two ways to fix, and you must pick one per resource-owning class:

**A. Deep copy** — give each copy its own resource:
```cpp
IntBox(const IntBox& other) : ptr_(new int(*other.ptr_)) {}  // copy the pointed-to value
```

**B. Forbid copying** — the resource has one owner, period (common in FSW):
```cpp
IntBox(const IntBox&) = delete;             // copying is a compile error
IntBox& operator=(const IntBox&) = delete;
```

`= delete` makes the function unusable; trying to copy fails *at compile time* — exactly the
safety you want. (This is what m05's `unique_ptr` does.)

---

## 5. The Rule of 0 / 3 / 5

These rules tell you which special functions to write:

- **Rule of 0 (aim for this):** if your class owns *no raw resource* — its members are all
  well-behaved types (`int`, `std::string`, `unique_ptr`, other RAII types) — write **none**
  of the special functions. The compiler-generated ones are correct. *This should be most of
  your classes.* Push resource ownership into members that already manage themselves.

- **Rule of 3 (classic):** if you write **any** of { destructor, copy ctor, copy assignment },
  you almost certainly need **all three** — owning a resource implies all three matter.

- **Rule of 5 (modern):** with move semantics, the full set is { dtor, copy ctor, copy assign,
  move ctor, move assign }. If you manage a resource by hand, consider all five.

**Practical FSW guidance:** prefer **Rule of 0** by composing RAII members. When you *must*
manage a resource directly, the cleanest is often "destructor + delete the copies + define the
moves" — single ownership that can be *moved* but not *copied*.

---

## 6. Move semantics — transferring ownership cheaply

A **move** transfers a resource from one object to another, leaving the source empty — instead
of duplicating it. It's how you hand off ownership without a deep copy.

```cpp
IntBox a(42);
IntBox b = std::move(a);   // MOVE: b steals a's pointer; a is left null/empty.
                           // No new allocation, no double-free (a won't delete what it gave up).
```

A move constructor "steals" the guts and nulls the source so the source's destructor does
nothing harmful:

```cpp
IntBox(IntBox&& other) noexcept : ptr_(other.ptr_) {   // take other's pointer
  other.ptr_ = nullptr;                                 // leave other empty & safe to destroy
}
```

`std::move` doesn't move anything itself — it just *casts* so the move constructor is chosen.
`T&&` is an "rvalue reference" = "a thing being moved from."

> **`>> COMPREHENSIVE`** — Mark moves `noexcept` (lets `std::vector` etc. move instead of copy
> on resize). The compiler may *elide* copies/moves entirely (RVO — return value optimization),
> so returning big objects by value is cheap and idiomatic. The deep rabbit hole — rvalue vs
> lvalue, perfect forwarding, `std::forward` — is for later; you can be productive long before
> mastering it. FSW note: moves matter less when you've banned the heap (nothing to "steal"),
> but you'll still see them in host-side tooling and STL-backed code.

---

## 7. Worked example

`example/buffer.{h,cc}` is a heap-owning `Buffer` class done *right*: deep-copyable AND
movable, with logging so you can watch copy vs move happen. `main.cc` triggers each path.

```bash
cd m04_classes
bazel run  //example:buffer_demo
bazel test //example:buffer_test
```

Watch the log: see "deep copy" fire on assignment but "move" fire on `std::move`/returns.

---

## 8. Your exercise

`exercise/` gives you `OwnedArray` — owns a `new[]` int array. The skeleton compiles but the
special functions are wrong/missing (it would double-free). Your job: make it a correct
Rule-of-5 type (deep copy + move + destructor). Tests check deep-copy independence, move
emptiness, and no leaks. Details in `exercise/README.md`. Reference in `solution/`.

---

## Checklist before m05

- [ ] I can list the six special member functions and when each runs.
- [ ] I can explain why default (shallow) copy double-frees a pointer-owning class.
- [ ] I can fix it two ways: deep copy, or `= delete` the copies.
- [ ] I can state the Rule of 0/3/5 and why Rule of 0 is the goal.
- [ ] I can write a move constructor that steals + nulls the source.
- [ ] I know `std::move` is a cast, not an action.

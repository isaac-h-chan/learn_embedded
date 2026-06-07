# Exercise — `WidgetRegistry` that owns via `unique_ptr`

Build a registry that *owns* widgets and lets callers *borrow* them. Cements owner-vs-borrower.

## Files
```
exercise/
  widget.h        <- Widget + WidgetRegistry declarations; some TODO.
  widget.cc       <- TODOs: implement Add / Find / Remove.
  widget_test.cc  <- given. Make pass.
  BUILD.bazel     <- complete.
```

## Implement
On `WidgetRegistry`:
1. `void Add(std::unique_ptr<Widget> w)` — take ownership: move it into the internal
   `std::vector<std::unique_ptr<Widget>>`.
2. `Widget* Find(int id) const` — return a **non-owning** raw pointer to the widget with that
   id, or `nullptr`. (Borrow — do NOT release ownership.)
3. `bool Remove(int id)` — destroy the widget with that id (erase it from the vector, which
   frees it). Return true if found. The provided `Widget` logs its destruction so the test
   can confirm it was freed exactly once.
4. `std::size_t Count() const` — number of owned widgets.

## Specs the tests enforce
- After `Add`, `Count()` increases and `Find` returns the widget.
- `Find` of an absent id returns `nullptr`.
- `Remove` frees the widget (live-count drops) and returns true; removing absent returns false.
- Destroying the registry frees all remaining widgets (no leak).

## Run
```bash
cd m05_smart_pointers
bazel test //exercise:widget_test
```

## Hints
- Move into a vector: `widgets_.push_back(std::move(w));`
- Borrow from a `unique_ptr`: `ptr.get()` gives the raw `Widget*` without giving up ownership.
- Erase by predicate (C++17): loop and `widgets_.erase(it)`, or use the example's style.

Reference in `solution/`.

# Exercise — make `OwnedArray` a correct Rule-of-5 type

`OwnedArray` owns a heap `int[]`. The skeleton has the constructor + destructor but the
copy/move operations are missing — as given it would **double-free** if copied. Fix it.

## Files
```
exercise/
  owned_array.h   <- declarations; some special members are TODO.
  owned_array.cc  <- TODOs: implement copy + move correctly.
  owned_array_test.cc <- given. Make pass.
  BUILD.bazel     <- complete.
```

## Implement (Rule of 5)
1. **Copy constructor** — DEEP copy: allocate a new array, copy each element.
2. **Copy assignment** — DEEP copy into an existing object (release old first, or use
   copy-and-swap like the example).
3. **Move constructor** — steal the pointer + size, null/zero the source.
4. **Move assignment** — release ours, steal theirs, null the source.
   (Destructor + the size ctor are already provided.)

## Specs the tests enforce
- Deep copy is independent: modifying a copy must not change the original.
- Move empties the source: after `b = std::move(a)`, `a.size() == 0`.
- No double-free / no leak (the test exercises copies and moves across scopes).

## Run
```bash
cd m04_classes
bazel test //exercise:owned_array_test
```

## Hints
- `new int[n]()` zero-inits. Free with `delete[]` (array form!), never `delete`.
- In move ops, after stealing, set source's `data_ = nullptr; size_ = 0;` so its destructor
  is harmless.
- In copy assignment, guard against self-assignment OR use the copy-and-swap idiom (which
  handles it for free). The example uses copy-and-swap — study it.

Reference in `solution/`.

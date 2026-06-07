# Exercise — pointers, references, const correctness

Implement `ptrutil.cc`. Each function drills one idea. No heap allocation needed (or wanted).

## Files
```
exercise/
  ptrutil.h        <- declarations + per-function spec. READ.
  ptrutil.cc       <- TODOs.
  ptrutil_test.cc  <- given. Make pass.
  BUILD.bazel      <- complete.
```

## Functions to implement (specs in ptrutil.h)
1. `Swap(int& a, int& b)` — swap via references.
2. `LargerOf(int& a, int& b)` — return a **reference** to whichever is larger (so the caller
   can modify it). Drills: returning a reference to an existing object (safe — neither arg is
   a local).
3. `SumConst(const int* data, std::size_t n)` — sum `n` ints. `const` pointer: you read, never
   write. Drills pointer + array traversal + const-correctness.
4. `ScaleAll(int* data, std::size_t n, int factor)` — multiply each of `n` ints in place.
   Drills writing through a non-const pointer.

## Run
```bash
cd m02_memory
bazel test //exercise:ptrutil_test
```

## Watch out for
- Returning a reference to a **local** variable = dangling = UB. In `LargerOf` you return a
  reference to one of the *parameters*, which alias the caller's variables — that's fine.
  (The test relies on it.)
- Off-by-one in the loops. `for (std::size_t i = 0; i < n; ++i)`.

Reference in `solution/`.

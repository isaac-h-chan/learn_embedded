# Exercise — implement `vec2` across a header/source split

Practice the declaration/definition split and fix the build.

## Files
```
exercise/
  vec2.h        <- declarations given. READ them.
  vec2.cc       <- TODO: write the definitions.
  vec2_test.cc  <- given. Make these pass.
  BUILD.bazel   <- INCOMPLETE: fix deps so it links.
```

## Tasks
1. In `vec2.cc`, define every function declared in `vec2.h`:
   - `Add(a, b)` — component-wise vector add.
   - `Dot(a, b)` — dot product: `a.x*b.x + a.y*b.y`.
   - `LengthSquared(v)` — `Dot(v, v)`. (We avoid `sqrt` on purpose — m12 covers why FSW is
     wary of float ops; length-squared is a common trick to compare distances without sqrt.)
2. In `BUILD.bazel`, make sure the test target depends on `:vec2`.
3. Run:
   ```bash
   cd m01_cpp_model
   bazel test //exercise:vec2_test
   ```

## Things to try (cement the model)
- Before implementing, run the test. Read the **linker** error ("undefined reference to
  `Add`") — that's "declared, used, never defined." Now define it. Error gone.

Reference answer in `solution/`. Try first.

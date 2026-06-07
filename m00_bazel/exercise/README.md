# Exercise — finish the `temperature` package

You're given a half-built Bazel package. Make it build, run, and test green.

## What's here

```
exercise/
  BUILD.bazel        <- INCOMPLETE. You finish it.
  temperature.h      <- complete. The library's public interface. READ it.
  temperature.cc     <- has TODOs. You implement.
  tempmon.cc         <- complete. A binary that uses the library.
  temperature_test.cc<- complete. The tests you must make pass.
```

## Your tasks

### 1. Finish `BUILD.bazel`
It currently declares only the `temperature` library, and incompletely. Add:
- the missing fields to the `temperature` `cc_library`,
- a `cc_binary` named `tempmon` (srcs `tempmon.cc`, depends on `:temperature`),
- a `cc_test` named `temperature_test` (srcs `temperature_test.cc`, depends on
  `:temperature` and `@googletest//:gtest_main`).

### 2. Implement the TODOs in `temperature.cc`
Two functions: `CelsiusToFahrenheit` and `IsWithinLimits`. Specs are in `temperature.h`.

### 3. Make it pass
```bash
cd m00_bazel
bazel build //exercise:tempmon
bazel run   //exercise:tempmon
bazel test  //exercise:temperature_test
```

All green = done. Stuck on the build syntax? The `example/BUILD.bazel` next door is your
cheat sheet. Stuck completely? `solution/` has the answer — but try first.

## Why this matters for FSW

A "temperature within limits" check is a real flight pattern: sensors report values,
software decides if they're in a safe band and raises a fault if not. You'll build far more
of these. Today it's just an excuse to practice the build system.

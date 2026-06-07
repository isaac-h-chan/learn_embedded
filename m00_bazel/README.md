# M00 — Bazel from scratch

> **Goal:** Understand what Bazel is, write your first `BUILD` files, and build + run + test
> C++ code. By the end you can navigate any Bazel C++ repo your team throws at you.

You start here — not with C++ — on purpose. **FSW teams live inside their build system.**
Your daily loop will be `bazel build`, `bazel test`, `bazel run`. If the build system is a
black box, everything else is too.

---

## 1. What is Bazel, and why does your team use it?

You know Java → think Maven/Gradle. You know C → think `gcc file.c -o out` or a `Makefile`.
Bazel is a **build system**, like those, but with three properties FSW teams care about:

1. **Hermetic.** A build depends *only* on declared inputs. It doesn't quietly pick up a
   library installed on your laptop. Same inputs → same output, on any machine. For flight
   software this is huge: the binary that flies must be **reproducible** — rebuildable
   bit-for-bit, years later, for audits and certification.

2. **Incremental & correct.** Bazel tracks a dependency graph. Change one file, it rebuilds
   *exactly* what's affected and nothing more. No `make clean` superstition.

3. **Scales to a monorepo.** One repo, thousands of targets, multiple languages, multiple
   target architectures (your laptop *and* the flight CPU). Bazel handles "build this for
   the spacecraft's ARM chip" vs "build this for my x86 laptop to test" cleanly.

> **`>> COMPREHENSIVE`** — Bazel came out of Google's internal "Blaze." Its model is the basis
> for a whole family (Buck, Pants). The hermeticity comes from running actions in a sandbox
> with only declared inputs visible. Deep dive later: remote caching (your teammate's build
> artifacts become yours), remote execution (build on a farm), and toolchain resolution
> (how Bazel picks the right compiler for the target platform). For FSW, cross-compilation
> toolchains are the big topic — we hit that in **m09**.

---

## 2. The vocabulary

| Term | Meaning |
|------|---------|
| **Workspace / module** | The root of a project. Marked by a `MODULE.bazel` file. |
| **Package** | Any directory containing a `BUILD.bazel` file. |
| **Target** | A buildable thing inside a package: a library, a binary, a test. |
| **Label** | The address of a target: `//path/to/package:target_name`. |
| **Rule** | The *kind* of a target: `cc_binary`, `cc_library`, `cc_test`. |

A label like `//example:hello` reads as: "in this workspace (`//`), package `example`,
target `hello`."

> **`>> COMPREHENSIVE`** — `MODULE.bazel` (Bzlmod) is the modern dependency system, replacing
> the older `WORKSPACE` file you'll still see in legacy repos. If your team's repo has a big
> `WORKSPACE` file, it predates Bzlmod — same concepts, older syntax. We use `MODULE.bazel`.

---

## 3. The three C++ rules you'll use constantly

```python
cc_library(        # reusable code, compiled once, linked into things that need it
    name = "math",
    srcs = ["math.cc"],      # .cc implementation files
    hdrs = ["math.h"],       # .h headers that DEPENDENTS are allowed to #include
)

cc_binary(         # an executable you can `bazel run`
    name = "hello",
    srcs = ["hello.cc"],
    deps = [":math"],        # depends on the math library above (`:` = same package)
)

cc_test(           # an executable Bazel knows is a test (`bazel test`)
    name = "math_test",
    srcs = ["math_test.cc"],
    deps = [":math", "@googletest//:gtest_main"],
)
```

Key idea you must internalize coming from Java: **`hdrs` is the public interface.** If target
A depends on target B, A can only `#include` the headers B listed in `hdrs`. Bazel *enforces*
this. It's like `public`/`private` but at the build-target level. This strictness is exactly
what keeps a million-line FSW codebase from turning to spaghetti.

---

## 4. The daily commands

```bash
bazel build //example:hello     # compile + link, don't run
bazel run   //example:hello     # build then execute
bazel test  //example:math_test # build + run the test, report pass/fail
bazel build //...               # build EVERYTHING in the workspace
bazel test  //...               # test everything
```

`//...` means "all targets, recursively." You'll type `bazel test //...` before every commit.

> **`>> COMPREHENSIVE`** — Useful later: `bazel query 'deps(//example:hello)'` shows the full
> dependency tree. `bazel query 'rdeps(//..., //example:math)'` shows everything that depends
> on `math` — gold when you're about to change a widely-used module and need to know the blast
> radius. On a flight codebase, knowing the blast radius of a change *is the job*.

---

## 5. Walk the worked example

Look at `example/`:

```
example/
  BUILD.bazel    <- defines the targets
  hello.cc       <- a cc_binary that uses the library
  math.h         <- library header (the public interface)
  math.cc        <- library implementation
  math_test.cc   <- a cc_test
```

Read each file. Then build and run from **inside `m00_bazel/`**:

```bash
cd m00_bazel
bazel run  //example:hello
bazel test //example:math_test
```

Watch what Bazel prints: it resolves the dependency graph, compiles `math.cc` once, links it
into both `hello` and the test. Change `math.cc`, rerun — note it *only* recompiles what's
needed.

---

## 6. Your exercise

In `exercise/` there's a half-built package. A `temperature` library is declared but its
`BUILD.bazel` is incomplete and the implementation has TODOs. Your job:

1. Finish `exercise/BUILD.bazel` so the library, binary, and test all build.
2. Implement the TODO'd functions in `temperature.cc`.
3. Make the test pass: `bazel test //exercise:temperature_test`

Full instructions in `exercise/README.md`. A reference answer is in `solution/` — try first.

---

## Checklist before moving to m01

- [ ] I can explain hermetic builds and why FSW wants them.
- [ ] I can read a label like `//foo:bar`.
- [ ] I know the difference between `cc_library`, `cc_binary`, `cc_test`.
- [ ] I understand that `hdrs` defines what dependents may `#include`.
- [ ] `bazel test //...` passes in this module.

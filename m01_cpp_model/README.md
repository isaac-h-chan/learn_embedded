# M01 — The C++ compilation model

> **Goal:** Understand what actually happens when C++ code becomes a program. Headers,
> translation units, the preprocessor, the linker. This is the mental model Java hid from you
> and the one every confusing C++ error message assumes you already have.

You know Java: one `.java` file → `javac` → `.class`, the JVM links things at runtime by
name, and `import` just makes names visible. **C++ is nothing like this.** Getting this model
straight now prevents 80% of beginner pain later.

---

## 1. The pipeline: source → program

A C++ program is built in distinct stages. Know them by name:

```
  your .cc files
        │  (1) PREPROCESSOR  — handles #include, #define. Pure text substitution.
        ▼
  translation units (one big expanded text per .cc)
        │  (2) COMPILER      — each TU compiled INDEPENDENTLY to an object file (.o)
        ▼
  object files (.o)  — machine code, but with "holes" for things defined elsewhere
        │  (3) LINKER        — stitches .o files together, fills the holes
        ▼
  executable (or library)
```

Three facts that follow, and that trip up every Java dev:

- **The compiler sees one translation unit at a time.** It does *not* see your other files.
  It only knows about things you've *declared* in the current TU (usually via a header).
- **`#include` is literally copy-paste.** The preprocessor pastes the header's text in. No
  namespaces of files, no module system (pre-C++20). Just text.
- **The linker matches things up by name at the end.** "undefined reference to `Foo`" =
  you declared `Foo` and used it, but no `.o` file actually *defined* it. A linker error,
  not a compiler error — different stage, different fix.

> **`>> COMPREHENSIVE`** — C++20 added real *modules* (`import std;`) which fix a lot of this,
> but FSW codebases move slowly and you'll be in the `#include` world for years. Worth knowing
> modules exist; don't expect them at work yet. Also: the compiler stage itself has sub-stages
> (parse → semantic analysis → optimize → codegen); when you read about `-O2`, that's the
> optimizer. We revisit optimization + `volatile` interactions in m08.

---

## 2. Declaration vs definition — the distinction that matters most

- A **declaration** says *"this thing exists, here's its name and type."*
- A **definition** says *"...and here is its actual body / storage."*

```cpp
int Add(int a, int b);          // DECLARATION — a promise. No body.

int Add(int a, int b) {         // DEFINITION — the real thing.
  return a + b;
}
```

Rule of thumb:
- **Headers (`.h`) contain declarations.** They're the "what exists" you share with others.
- **Implementation files (`.cc`) contain definitions.** The "how" — compiled once.

You can declare a thing many times. You may define it **exactly once** across the whole
program — the **One Definition Rule (ODR)**. Define `Add` in two `.cc` files → linker error:
"duplicate symbol."

This is *why* the header/source split exists: everyone `#include`s the header (declaration,
many times, fine) but only one `.cc` defines it (once, linked in).

---

## 3. Headers, include guards, and why

Because `#include` is copy-paste, if two headers both include a third, you'd paste the third
twice into one TU → "redefinition" errors. The fix, on **every** header:

```cpp
#ifndef MY_THING_H_      // "if not already defined this guard macro..."
#define MY_THING_H_      // ...define it, and include the body below. Second time through,
                         // the macro IS defined, so the body is skipped.
// ... declarations ...
#endif  // MY_THING_H_
```

(You'll also see `#pragma once` — shorter, non-standard but universally supported. Many FSW
style guides mandate the explicit `#ifndef` guard for portability/auditability. Use whatever
your team uses; this suite uses `#ifndef`.)

> **`>> COMPREHENSIVE`** — What may live in a header safely (because it's not a "definition"
> for ODR purposes, or is exempt): declarations, `inline` functions, `constexpr`, templates,
> `class` definitions, and `static`/`inline` constants. Putting a *non-inline* function body
> or a global variable definition in a header that's included by 2+ TUs = ODR violation =
> linker error. This is the #1 beginner header mistake.

---

## 4. How this maps to Bazel (tie-in to m00)

Remember `cc_library(srcs=[...], hdrs=[...])`?

- `hdrs` = the **declarations** you let dependents `#include`.
- `srcs` = the **definitions**, compiled into object files Bazel links for you.

Bazel is automating exactly the pipeline above: it runs the compiler per-`.cc`, then the
linker. When you get "undefined reference," 90% of the time the fix in Bazel-land is "I forgot
to add the library to `deps`" — the definition's `.o` never got linked in. Now you know *why*.

---

## 5. Worked example

`example/` has a deliberately multi-file program so you can see TUs and linking for real:

```
example/
  greeter.h     <- declarations (interface)
  greeter.cc    <- definitions  (one TU)
  main.cc       <- uses greeter (another TU)
  greeter_test.cc
```

Read all four. Note `main.cc` and `greeter.cc` never see each other — they only share
`greeter.h`. Build it:

```bash
cd m01_cpp_model
bazel run  //example:app
bazel test //example:greeter_test
```

Then experiment (great for cementing it):
- Delete `#include "example/greeter.h"` from `main.cc`. Read the *compiler* error.
- Put it back. Now in `example/BUILD.bazel`, remove `:greeter` from `app`'s `deps`. Read the
  *linker* error. Feel the difference between the two stages.

---

## 6. Your exercise

`exercise/` gives you a header with declarations and an empty-ish `.cc`. You must:
1. Write the **definitions** in `vec2.cc` matching the **declarations** in `vec2.h`.
2. Fix the `BUILD.bazel` so it links.
3. Pass `bazel test //exercise:vec2_test`.

Details in `exercise/README.md`. Reference in `solution/`.

---

## Checklist before m02

- [ ] I can name the 3 pipeline stages and what each does.
- [ ] I can explain declaration vs definition and the One Definition Rule.
- [ ] I know why headers need include guards.
- [ ] I can tell a compiler error from a linker error and know each maps to a different fix.
- [ ] I see how `hdrs`/`srcs`/`deps` in Bazel mirror this model.

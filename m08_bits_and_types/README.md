# M08 — Fixed-width types, bit manipulation, `volatile`, endianness, packing

> **Goal:** Work at the bit and byte level — the native language of embedded. Fixed-width
> integers, bit ops, register fields, `volatile`, endianness, and struct packing. This is
> where "embedded" really starts; everything in Phase 1 was the foundation.

Flight software talks to hardware and to other systems through **raw bytes**: register values,
packet fields, sensor words. You must control *exact* widths and bit layouts. `int` ("some
size, maybe 32, maybe not") is not good enough here.

---

## 1. Fixed-width integer types — use these, not `int`

`int`/`long` have *implementation-defined* sizes. On embedded that's a bug waiting to happen.
Use `<cstdint>` exact-width types **everywhere** hardware/protocol layout matters:

```cpp
#include <cstdint>

uint8_t  reg;     // exactly 8 bits, unsigned   (a byte / register)
uint16_t word;    // exactly 16 bits
uint32_t addr;    // exactly 32 bits
int32_t  signed_count;
```

| Type | Bits | Use |
|------|------|-----|
| `uint8_t` / `int8_t` | 8 | bytes, registers, flags |
| `uint16_t` / `int16_t` | 16 | sensor words, short counters |
| `uint32_t` / `int32_t` | 32 | addresses, large counts, timestamps |
| `uint64_t` / `int64_t` | 64 | wide counters, time-since-epoch |

Also: `size_t` for sizes/indices, `intptr_t`/`uintptr_t` when you must treat a pointer as an
integer (register addresses — m09). **Rule: prefer unsigned for bit patterns/registers**;
signed overflow is undefined behavior, unsigned wraps cleanly.

> **`>> COMPREHENSIVE`** — `int_fast8_t`/`int_least16_t` families (optimize for speed vs space),
> `UINT32_C(x)` macros for correctly-typed constants, and *integer promotion* — the sneaky
> rule that `uint8_t a, b; a + b` computes in `int`, so `~a` and shifts can surprise you. m12
> goes deeper on integer pitfalls; for now: cast deliberately, watch promotions in bit math.

---

## 2. Bit manipulation — the core operators

```cpp
//  &  AND     |  OR      ^  XOR     ~  NOT     <<  left shift   >>  right shift
```

The five idioms you'll use constantly (let `reg` be a `uint32_t`, `n` a bit index):

```cpp
reg |=  (1u << n);          // SET bit n          -> bit becomes 1
reg &= ~(1u << n);          // CLEAR bit n        -> bit becomes 0
reg ^=  (1u << n);          // TOGGLE bit n
bool set = (reg >> n) & 1u; // TEST bit n         -> is it 1?
reg = (reg & ~mask) | val;  // WRITE a field      -> replace masked bits with val
```

`1u << n` builds a **mask** with only bit `n` set. `~mask` is its inverse (all bits except n).
These four/five lines are 90% of register programming. Memorize them.

**Multi-bit fields** (e.g. bits 4–6 hold a 3-bit mode):
```cpp
constexpr uint32_t kModeShift = 4;
constexpr uint32_t kModeMask  = 0x7u << kModeShift;   // 3 bits at position 4
uint32_t mode = (reg & kModeMask) >> kModeShift;      // EXTRACT
reg = (reg & ~kModeMask) | ((new_mode << kModeShift) & kModeMask);  // INSERT
```

---

## 3. `volatile` — tell the compiler "this can change behind your back"

```cpp
volatile uint32_t* status_reg = reinterpret_cast<volatile uint32_t*>(0x4000'1000);
while ((*status_reg & kReadyBit) == 0) { /* wait for hardware */ }
```

Without `volatile`, the optimizer may decide `*status_reg` "never changes" inside the loop and
read it **once**, looping forever. `volatile` forces an *actual memory access every time* —
essential for **memory-mapped hardware registers** (m09) and variables shared with an ISR
(m10).

**Critical caveat:** `volatile` is about *the compiler not optimizing away/reordering accesses
to that location*. It is **NOT** thread-safety and **NOT** atomicity. For concurrency you need
`std::atomic` (m10). New embedded devs constantly confuse these — don't.

> **`>> COMPREHENSIVE`** — Registers are often modeled as `volatile` struct members mapped at a
> fixed address (m09). Subtleties: `volatile` doesn't prevent the *CPU* from reordering (need
> memory barriers for that), and read-modify-write on a volatile (`reg |= bit`) is two
> accesses, not atomic — a race with an ISR. m10 untangles volatile vs atomic vs barriers.

---

## 4. Endianness — byte order matters on the wire

A `uint32_t` `0x11223344` occupies 4 bytes — but in what order in memory?
- **Big-endian:** `11 22 33 44` (most-significant byte first). Network/many spacecraft buses.
- **Little-endian:** `44 33 22 11` (least-significant first). x86, most ARM.

When you send/receive multi-byte values across a bus or parse a packet, you must serialize to
an *agreed* byte order, not assume the CPU's. Do it explicitly with shifts (portable):

```cpp
// pack a uint16_t into a buffer, big-endian, no matter the CPU:
buf[0] = static_cast<uint8_t>(value >> 8);    // high byte first
buf[1] = static_cast<uint8_t>(value & 0xFF);  // low byte
// unpack big-endian:
uint16_t v = (uint16_t(buf[0]) << 8) | uint16_t(buf[1]);
```

Shift-based pack/unpack is endian-*independent* and the safe default for flight protocols.

---

## 5. Struct packing & alignment

The compiler inserts **padding** between struct members for alignment, so `sizeof(struct)`
isn't always the sum of members. This bites you when a struct must match a hardware register
block or a wire format byte-for-byte.

```cpp
struct Telemetry {     // may have hidden padding -> NOT safe to blast over a bus as-is
  uint8_t  id;         // 1 byte ... then 1 byte padding so the uint16 aligns
  uint16_t value;      // 2 bytes
};                     // sizeof might be 4, not 3
```

For exact layout, either **serialize field-by-field with shifts** (preferred, portable — see
§4) or use a packed struct (`#pragma pack` / `__attribute__((packed))`) — but packed structs
have their own hazards (unaligned access faults on some CPUs). FSW style usually favors
explicit serialization; learn your team's convention.

> **`>> COMPREHENSIVE`** — Alignment rules, `alignas`/`alignof`, why misaligned access traps on
> some architectures, `static_assert(sizeof(T) == N)` to lock layout at compile time, and the
> hazards of `reinterpret_cast`-ing a byte buffer to a struct (alignment + strict aliasing UB).
> The robust pattern is explicit (de)serialization functions with `static_assert`ed sizes —
> you'll see this all over flight code.

---

## 6. Worked example

`example/bits.{h,cc}` implements register-style bit helpers (`SetBit`, `ClearBit`, `TestBit`,
`ExtractField`, `InsertField`) and big-endian pack/unpack — all host-runnable, fully tested.

```bash
cd m08_bits_and_types
bazel run  //example:bits_demo
bazel test //example:bits_test
```

These are the exact operations you'll do against real registers in m09 — here you practice
the logic on plain `uint32_t`s where it's easy to inspect.

---

## 7. Your exercise

`exercise/` has you implement a small "register field" library + big/little-endian
serialization for a mock telemetry word. Tests check bit math and round-trip
(pack→unpack→original). Details in `exercise/README.md`. Reference in `solution/`.

---

## Checklist before m09

- [ ] I use `<cstdint>` fixed-width types for anything hardware/protocol-related.
- [ ] I can set/clear/toggle/test a bit and extract/insert a multi-bit field from memory.
- [ ] I can explain what `volatile` does and that it is NOT atomicity/thread-safety.
- [ ] I can pack/unpack a multi-byte value to a chosen endianness with shifts.
- [ ] I know struct padding exists and why exact layout needs explicit serialization.

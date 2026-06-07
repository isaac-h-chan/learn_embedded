# Exercise — register fields + endian serialization

Implement bit-field helpers and big/little-endian (de)serialization for a 32-bit telemetry
word. These are the exact ops you'll run against real registers and wire protocols.

## Files
```
exercise/
  regfield.h        <- declarations + spec. READ.
  regfield.cc       <- TODOs.
  regfield_test.cc  <- given. Make pass.
  BUILD.bazel       <- complete.
```

## Implement (all on `uint32_t` / byte buffers)
1. `SetBits(reg, mask)` — return reg with all bits in `mask` set.
2. `ClearBits(reg, mask)` — return reg with all bits in `mask` cleared.
3. `ReadField(reg, shift, width)` — extract a `width`-bit field at `shift`.
4. `WriteField(reg, shift, width, value)` — replace that field with `value` (mask `value` to
   width so overflow bits don't corrupt neighbors).
5. `PackBE32(value, out[4])` / `UnpackBE32(in[4])` — big-endian 32-bit pack/unpack.
6. `PackLE32(value, out[4])` / `UnpackLE32(in[4])` — little-endian 32-bit pack/unpack.

## Specs the tests enforce
- Bit set/clear affect only the masked bits.
- Field read/write are inverses; writing an over-wide value doesn't corrupt neighbors.
- BE vs LE produce reversed byte orders; each round-trips (pack→unpack→original).

## Run
```bash
cd m08_bits_and_types
bazel test //exercise:regfield_test
```

## Hints
- Field mask: `((1u << width) - 1u) << shift`. Watch `width == 32` (shift by 32 is UB) — the
  tests use widths < 32, but guarding is good practice (see how the example did it).
- BE: high byte at `out[0]`. LE: low byte at `out[0]`.
- Extract one byte: `static_cast<uint8_t>(value >> (8 * k))`.

Reference in `solution/`.

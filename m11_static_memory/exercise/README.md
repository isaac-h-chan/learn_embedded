# Exercise — `PacketPool<N>`: a pool of telemetry packet buffers

Implement an object pool for fixed-size telemetry packets. No heap; O(1) acquire/release;
refuse (nullptr) when exhausted.

## Files
```
exercise/
  packet_pool.h     <- Packet struct + PacketPool skeleton with TODOs. Header-only.
  packet_pool_test.cc <- given. Make pass.
  BUILD.bazel       <- complete.
```

## Implement (in packet_pool.h)
`template <std::size_t N> class PacketPool` over a fixed `Packet slots_[N]`:
1. `Packet* Acquire()` — return a free slot (mark it used, ++used), or nullptr if all used.
2. `void Release(Packet* p)` — mark the slot for `p` free again (--used). Ignore if already
   free or out of range.
3. `std::size_t used() const`, `std::size_t capacity() const` (returns N).

Use a `bool in_use_[N]` free-list, like the example's `Pool`. Compute a slot index from a
pointer with `p - slots_`.

## Specs the tests enforce
- Acquire returns distinct non-null slots up to N, then nullptr.
- `used()` tracks correctly.
- Release makes a slot reusable; a re-acquire never returns a slot already in use.
- Releasing then re-acquiring N times never exceeds capacity.

## Run
```bash
cd m11_static_memory
bazel test //exercise:packet_pool_test
```

Reference in `solution/`.

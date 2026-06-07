# Exercise — `RingBuffer<T, N>`: a fixed-capacity circular FIFO

Build the most common FSW data structure: a no-heap, fixed-capacity ring buffer (circular
queue). Sensor samples, command queues, and telemetry all use these.

## Files
```
exercise/
  ring_buffer.h        <- template skeleton with TODOs. Header-only.
  ring_buffer_test.cc  <- given. Make pass.
  BUILD.bazel          <- complete (header-only lib + test).
```

## What a ring buffer is
A fixed array used circularly. A `head` index marks where to read (pop), a `tail` where to
write (push); both wrap around modulo capacity. FIFO order. When full, you refuse (or
overwrite — here we refuse). No heap, ever; O(1) push/pop with bounded timing — perfect FSW.

```
capacity N=4:   [ _ , a , b , _ ]
                       ^head    ^tail
push c -> tail wraps:  [ _ , a , b , c ]   (then tail wraps to index 0)
pop   -> returns a, head advances
```

## Implement (in `ring_buffer.h`)
`template <typename T, std::size_t N> class RingBuffer` with:
1. `bool Push(const T& v)` — append; return false if full.
2. `bool Pop(T* out)` — remove oldest into `*out`; return false if empty.
3. `bool empty() const`, `bool full() const`.
4. `std::size_t size() const` — current element count.
5. `std::size_t capacity() const` — returns N.

Suggested members: `T data_[N];  std::size_t head_ = 0, tail_ = 0, count_ = 0;`
Tracking an explicit `count_` is the simplest correct approach (distinguishes full vs empty,
which pure head/tail can't without a sacrificed slot).

Index advance: `tail_ = (tail_ + 1) % N;`

## Specs the tests enforce
- FIFO order (first pushed is first popped).
- `Push` on full returns false and doesn't corrupt.
- `Pop` on empty returns false.
- Wrap-around works: push/pop past the end and indices wrap correctly.
- `size()` tracks correctly through interleaved push/pop.

## Run
```bash
cd m06_templates_stl
bazel test //exercise:ring_buffer_test
```

Reference in `solution/`. (m10 revisits this made safe for interrupts.)

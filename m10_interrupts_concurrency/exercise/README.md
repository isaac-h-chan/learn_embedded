# Exercise — `SpscQueue<T, N>`: lock-free single-producer/single-consumer queue

Build the embedded ISR↔main handoff structure: a lock-free SPSC ring buffer using atomic
head/tail indices. No locks, no shared counter.

## Files
```
exercise/
  spsc_queue.h     <- skeleton with TODOs. Header-only.
  spsc_queue_test.cc <- given (single-threaded + concurrent). Make pass.
  BUILD.bazel      <- complete (links pthread).
```

## The design (why it's lock-free safe)
- Producer thread/ISR calls **only** `Push` — it writes `tail_`, reads `head_`.
- Consumer thread/main calls **only** `Pop` — it writes `head_`, reads `tail_`.
- Each index is a `std::atomic<std::size_t>`. Neither side writes the other's index, so no
  lock is needed. One slot is left empty so "full" and "empty" are distinguishable without a
  shared count (which both sides would write → racy).

empty:  head == tail
full:   (tail + 1) % N == head

## Implement (in spsc_queue.h)
1. `bool Push(const T& v)`:
   - read `tail` (relaxed); compute `next = (tail+1)%N`.
   - if `next == head_.load(acquire)` → full → return false.
   - `data_[tail] = v;` then `tail_.store(next, release);` return true.
2. `bool Pop(T* out)`:
   - read `head` (relaxed); if `head == tail_.load(acquire)` → empty → false.
   - `*out = data_[head];` then `head_.store((head+1)%N, release);` return true.

The `release` store / `acquire` load pairing is what safely publishes the data write to the
other thread — don't use `relaxed` for those.

## Specs the tests enforce
- Single-threaded push/pop FIFO + full/empty edges.
- Concurrent: a producer thread pushes 1..N, a consumer sums them; total must match
  N*(N+1)/2 (nothing lost or duplicated).

## Run
```bash
cd m10_interrupts_concurrency
bazel test //exercise:spsc_queue_test
```

Reference in `solution/`. (Compare to m06's single-threaded RingBuffer — note the count_ is
gone, replaced by atomic indices + a reserved slot.)

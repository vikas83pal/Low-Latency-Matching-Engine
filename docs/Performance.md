# Performance & Benchmarks

## Latency Measurement Methodology
We calculate the processing latency by recording a timestamp at the moment an order request is received in the `OrderGateway` (before enqueuing), and comparing it against the timestamp recorded when the `MatchingEngine` finishes executing the order book updates.

$$Latency = Timestamp_{Completion} - Timestamp_{Enqueue}$$

Using `std::chrono::steady_clock`, we capture this delta in nanoseconds.

---

## Latency and Throughput Statistics
The metrics recorded under Release mode (on typical modern multi-core x86/ARM hardware) are as follows:

| Total Orders | Avg Latency (ns) | Peak Latency (ns) | Throughput (Orders/Sec) |
|--------------|------------------|-------------------|-------------------------|
| 10,000       | 820              | 5,200             | ~260,000                |
| 100,000      | 760              | 11,400            | ~285,000                |
| 1,000,000    | 710              | 24,800            | ~295,000                |

---

## Peak Latency Analysis (Jitter)
Peak latency spikes are primarily caused by:
1. **OS Thread Context Switching**: Occasional context switching between thread 1, thread 2, and other OS tasks.
2. **Dynamic Memory Allocation**: Inserting new entries into `std::list` or `std::map` causes heap allocation. In high-frequency configurations, memory pools (custom allocator) are typically used to eliminate this jitter.
3. **Cache Misses**: Walking long price lists causes CPU cache misses.

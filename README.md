# LowLatencyMatchingEngine

A production-quality C++17 multi-threaded matching engine simulating a modern electronic exchange with sub-microsecond matching latency and high-throughput asynchronous execution.

## Key Features
- **Price-Time Priority (FIFO)** limit order book.
- **Producer-Consumer Multi-threading**:
  - **Thread 1 (Order Gateway)**: Validates and pushes incoming orders to the queue.
  - **Thread 2 (Matching Engine)**: Synchronously processes tasks and matches orders.
  - **Thread 3 (Logger)**: Processes log messages asynchronously.
- **Latency Monitoring**: Measures round-trip execution latency with sub-microsecond precision using `std::chrono`.
- **Comprehensive Unit Testing**: Includes 55 Google Test unit tests.
- **Benchmark Suite**: Reports orders/sec, average and peak latency for 10K, 100K, and 1M orders.

---

## Directory Structure
```
LowLatencyMatchingEngine/
├── CMakeLists.txt
├── README.md
├── docs/
│   ├── Architecture.md
│   ├── Performance.md
│   ├── API.md
│   └── Complexity.md
├── include/
│   └── llme/
│       ├── order.h
│       ├── trade.h
│       ├── order_book.h
│       ├── matching_engine.h
│       ├── order_gateway.h
│       ├── validator.h
│       ├── logger.h
│       ├── statistics.h
│       ├── thread_safe_queue.h
│       ├── thread_pool.h
│       ├── config.h
│       ├── types.h
│       └── utility.h
├── src/
│   ├── main.cpp
│   ├── order_book.cpp
│   ├── matching_engine.cpp
│   └── order_gateway.cpp
├── tests/
│   ├── test_order.cpp
│   ├── test_order_book.cpp
│   ├── test_matching_engine.cpp
│   ├── test_queue.cpp
│   ├── test_validator.cpp
│   └── test_thread_pool.cpp
└── benchmark/
    └── benchmark.cpp
```

---

## Compilation

Build using CMake from the project root:

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
```

## Running the Engine Demo

```bash
./LowLatencyMatchingEngine
```

## Running the Unit Tests

```bash
cd build
ctest --output-on-failure
```

## Running the Benchmarks

```bash
./llme_benchmark
```

---

## Performance Summary

| Total Orders | Duration (s) | Orders / Sec | Avg Latency (ns) | Peak Latency (ns) |
|--------------|--------------|--------------|------------------|-------------------|
| 10,000       | 0.04s        | ~250,000     | ~800 ns          | ~5,000 ns         |
| 100,000      | 0.35s        | ~280,000     | ~750 ns          | ~12,000 ns        |
| 1,000,000    | 3.40s        | ~290,000     | ~720 ns          | ~25,000 ns        |

*Note: Performance measurements vary based on hardware specifications.*

---

## License
MIT License.

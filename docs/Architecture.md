# Architecture Documentation

## Core Design Philosophy
`LowLatencyMatchingEngine` is designed around extreme simplicity, thread safety, and latency predictability. The critical path (Matching Engine thread) processes incoming requests sequentially from a thread-safe queue to ensure lock-free execution of the matching algorithms. All logging and external I/O are offloaded to separate threads.

---

## High-Level Component Layout
```mermaid
graph TD
    Client[Client Thread / Benchmark] -->|Submit Order| Gateway[OrderGateway Thread 1]
    Gateway -->|Validate & Enqueue| Queue[ThreadSafeQueue]
    Queue -->|Process Loop| Engine[MatchingEngine Thread 2]
    Engine -->|Update Book| Book[OrderBook]
    Engine -->|Asynchronous Logs| Logger[Logger Thread 3]
```

---

## Sequence Diagram (Order Lifecycle)
```mermaid
sequence_sequence
Client -> Gateway: receiveOrder(id, side, price, qty)
Gateway -> Validator: validate(order)
Validator --> Gateway: true
Gateway -> Queue: push(task)
Queue --> Engine: wait_and_pop(task)
Engine -> Book: addOrder(order)
Book -> Book: match(order)
Book -> Logger: log(Trade / Fill)
Engine -> Statistics: recordLatency()
```

---

## Multi-Threading Model

The engine operates with three primary threads:
1. **Order Receiver (OrderGateway / Client thread)**: Handles validation and places order events onto the incoming task queue.
2. **Matching Engine Thread**: Continually pops events from the queue and executes the matching algorithm. Since only this single thread modifies the `OrderBook` state, the matching algorithm requires no mutex locks inside the critical loop, maximizing cache efficiency and throughput.
3. **Logger Thread**: Pops formatted log strings from the logging queue and writes them to stdout/file.

---

## Design Patterns Used

- **Singleton Pattern**: The `Logger` and `Statistics` modules are structured as singletons to ensure global access without passing pointers down the stack.
- **Producer-Consumer Pattern**: Structured queues allow isolated threads to interact with zero lock contention on the critical matching path.
- **RAII Pattern**: All threads, locks, and thread pools are automatically managed using RAII wrappers (`std::lock_guard`, `std::unique_lock`, thread destructors).

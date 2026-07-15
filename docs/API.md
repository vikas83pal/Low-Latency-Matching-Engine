# API Reference

## Class: llme::Order
Tracks the life-cycle of a limit order.
- `Order(OrderId id, Side side, Price price, Quantity qty)`: Constructor.
- `OrderId id() const`: Returns unique order identifier.
- `Side side() const`: Side::Buy or Side::Sell.
- `Price price() const`: Order limit price.
- `Quantity qty() const`: Original quantity.
- `Quantity remainingQty() const`: Current unfilled quantity.
- `OrderStatus status() const`: Life status.
- `void fill(Quantity q)`: Reduces remaining quantity and updates status.
- `void cancel()`: Sets remaining quantity to 0 and status to Cancelled.

---

## Class: llme::OrderBook
Manages order levels and matches crossing books.
- `std::vector<Trade> addOrder(std::shared_ptr<Order> order)`: Matches against resting book or inserts.
- `bool cancelOrder(OrderId id)`: Cancels order by ID.
- `bool modifyOrder(OrderId id, Quantity qty)`: Modifies quantity. If quantity increases, loses priority.
- `std::optional<Price> bestBid() const`: Best bid price.
- `std::optional<Price> bestAsk() const`: Best ask price.

---

## Class: llme::MatchingEngine
Engine runloop (Thread-2).
- `void start()`: Launches thread.
- `void stop()`: Shuts down engine.
- `void submitOrder(std::shared_ptr<Order> order)`: Pushes add task.
- `void submitCancel(OrderId id)`: Pushes cancel task.
- `void submitModify(OrderId id, Quantity qty)`: Pushes modify task.

---

## Class: llme::OrderGateway
Client portal (Thread-1).
- `bool receiveOrder(OrderId id, Side side, Price price, Quantity qty)`: Validates and forwards order.
- `bool receiveCancel(OrderId id)`: Forwards cancel.
- `bool receiveModify(OrderId id, Quantity qty)`: Forwards modify.

---

## Class: llme::ThreadSafeQueue<T>
Thread-safe task pipeline queue.
- `void push(T value)`: Thread-safe push.
- `bool try_pop(T& value)`: Non-blocking pop. Returns true on success.
- `void wait_and_pop(T& value)`: Blocking pop using condition variable.
- `size_t size() const`: Element count.

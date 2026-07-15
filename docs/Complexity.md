# Complexity Analysis

This document outlines the time and space complexity of the algorithms and data structures implemented in the matching engine.

## Big-O Complexity Table

| Operation | Average Time Complexity | Worst-Case Time Complexity | Space Complexity |
|-----------|------------------------|---------------------------|------------------|
| **Add Order (No Match)** | $O(\log P)$ | $O(\log P)$ | $O(1)$ |
| **Add Order (Full Match)** | $O(\log P + K)$ | $O(P + N)$ | $O(K)$ |
| **Cancel Order** | $O(1)$ | $O(N)$ | $O(1)$ |
| **Modify Order (Reduce)** | $O(1)$ | $O(N)$ | $O(1)$ |
| **Modify Order (Increase)** | $O(\log P)$ | $O(P + N)$ | $O(1)$ |
| **Best Bid / Ask** | $O(1)$ | $O(1)$ | $O(1)$ |

Where:
- $P$ = Number of distinct price levels in the book.
- $N$ = Total number of active resting orders in the book.
- $K$ = Number of resting orders matched and consumed by the incoming order.

---

## Analysis & Explanations

### Add Order (No Match)
When an order does not cross, it is inserted into the appropriate `std::map` sorted by Price. Finding/inserting a price level in `std::map` takes $O(\log P)$ time. Appending the order pointer to the end of the `std::list` at that price level takes $O(1)$ time. Registering in the `unordered_map` lookup takes $O(1)$ amortized time.

### Cancel Order
Using the `std::unordered_map` lookup, we retrieve the `std::shared_ptr<Order>` in $O(1)$ time. We update the order's state and remove it from the list of orders at its price level. `std::list::erase` given an iterator is $O(1)$. Thus, cancelling is $O(1)$ on average.
In the worst case, hash collisions can degrade the lookup to $O(N)$.

### Best Bid / Ask
Since `std::map` maintains sorted keys, `bestBid()` and `bestAsk()` simply query the first element of the map via `begin()`, which takes $O(1)$ constant time.

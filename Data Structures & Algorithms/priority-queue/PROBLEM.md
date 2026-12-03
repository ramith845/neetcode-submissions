# Design Min Heap (Priority Queue)

Design a priority queue of integers, backed by a binary min-heap. The smallest value has the highest priority.

## Interface

Implement the `MinHeap` class:

| Method | Description | Required time |
|---|---|---|
| `MinHeap()` | Creates an empty heap. | O(1) |
| `void push(int val)` | Adds `val` to the heap. | O(log n) |
| `int pop()` | Removes and returns the smallest value. Returns `-1` if the heap is empty. | O(log n) |
| `int top()` | Returns the smallest value without removing it. Returns `-1` if the heap is empty. | O(1) |
| `void heapify(const vector<int>& nums)` | Replaces the contents of the heap with the values in `nums`. Does not modify `nums`. | O(n) |
| `int getSize()` | Returns the number of values in the heap. | O(1) |
| `bool isEmpty()` | Returns `true` if the heap has no values. | O(1) |

The times for `push` and `pop` do not include the occasional cost of growing the storage, so `push` is amortized.

## Rules

- Store the heap in a `std::vector<int>`, or in your own `DynamicArray` as an extra challenge.
- Do not use `std::priority_queue`, `std::set`, `std::multiset`, or any sorting or heap function from the standard library (`sort`, `make_heap`, `push_heap`, `pop_heap`, and so on).
- Do not keep the storage fully sorted.
- Write your own sift-up and sift-down helpers and make them `private`.

## Constraints

- `0 <= val, nums[i] <= 1,000,000,000` (so `-1` always means "empty")
- `0 <= nums.length <= 100,000`
- At most `100,000` method calls in total
- Duplicate values are allowed

## Example 1: basic operations and empty heap

Input:

```
["MinHeap", "isEmpty", "top", "pop",
 "push", 5, "push", 3, "push", 8, "push", 1,
 "getSize", "top", "pop", "pop", "pop", "pop", "pop", "isEmpty"]
```

Output:

```
[null, true, -1, -1,
 null, null, null, null,
 4, 1, 1, 3, 5, 8, -1, true]
```

## Example 2: heapify and duplicates

Input (the list after `"heapify"` is its argument):

```
["MinHeap", "heapify", [9, 4, 7, 1, 4, 2],
 "getSize", "pop", "pop", "push", 0,
 "pop", "pop", "pop", "pop", "pop", "getSize"]
```

Output:

```
[null, null,
 6, 1, 2, null,
 0, 4, 4, 7, 9, 0]
```

## Cases to test yourself

- `heapify` with an empty list, and with one value
- `heapify` on a heap that already has values (the old values must be gone)
- Input that is already sorted, and input sorted in reverse
- All values equal
- A node with a left child but no right child
- Many random operations, comparing each result with `std::priority_queue` in your test code only

## Follow-ups

1. Make it a template that accepts a comparator, so the same class works as a min-heap or a max-heap.
2. Store `(priority, item)` pairs. Then make items with equal priority come out in insertion order.
3. Use your heap to implement heap sort. Can you do it in place?
4. Add a way to change the priority of an item already in the queue. What extra data do you need to find it quickly?
5. Solve Top K Frequent Elements again using your own heap.

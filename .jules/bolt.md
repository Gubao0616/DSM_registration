## 2024-05-23 - kdtree optimization
**Learning:** Storing integer indices directly in the `void* data` pointer of a kdtree node (via `intptr_t` cast) eliminates the need for a separate `unordered_map` lookup. This reduces memory usage and improves cache locality during nearest neighbor searches, a critical path in ICP.
**Action:** When working with C-style generic data pointers (void*), consider if the data itself can fit within the pointer size (like an integer index) to avoid extra allocations or lookups.

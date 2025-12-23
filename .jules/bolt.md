## 2024-05-23 - Heap Allocation in Hot Loops
**Learning:** Frequent heap allocations (malloc/free) in the innermost loop of an algorithm (like ICP) can cause significant performance degradation.
**Action:** Use stack-allocated structures or object pooling for small, temporary objects in hot paths. For generic libraries, consider adding specialized allocation-free functions for common cases (e.g., 3D).

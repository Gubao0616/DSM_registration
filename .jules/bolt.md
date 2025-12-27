## 2024-05-23 - kdtree optimization
**Learning:** In tight loops like ICP, `std::unordered_map` lookups and small heap allocations (even if freed immediately) can dominate execution time.
**Action:** When working with custom data structures like `kdtree`, consider embedding data directly in the node (using `void* data`) to avoid external map lookups. Also, for fixed-dimension problems (like 3D), stack-allocating temporary structures (like hyperrectangles) instead of general `malloc` can yield significant speedups.

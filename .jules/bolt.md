## 2026-01-17 - Optimized ICP Indexing
**Learning:** In C++, `std::unordered_map` lookup in a tight loop (like closest point search) can be a significant bottleneck. Storing the index directly in the kdtree node (using `void* data`) eliminates the map lookup entirely.
**Action:** When using generic tree structures (like kdtree), always prefer storing payload directly in the node if supported, rather than using an external map.

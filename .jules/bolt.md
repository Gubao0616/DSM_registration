## 2024-05-23 - Removing hash map for index lookups in ICP
**Learning:** Storing an integer index directly in a pointer field (void*) of a C-style struct (kdtree node) is significantly faster than using an `std::unordered_map` to map the pointer to the integer. This is safe as long as `int` fits in `intptr_t`.
**Action:** Look for opportunities to store metadata directly in existing data structures rather than using auxiliary maps, especially in tight loops.

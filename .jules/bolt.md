## 2024-05-23 - [Direct Node Data vs Unordered Map]
**Learning:** Storing metadata directly in the node structure of a custom data structure (like kdtree) significantly outperforms maintaining a separate `std::unordered_map` for looking up that metadata, especially in hot loops. Pointer chasing is faster than hashing.
**Action:** When working with custom C/C++ data structures, check if they have `void* user_data` fields before creating auxiliary maps.

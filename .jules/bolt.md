## 2024-05-22 - kdtree allocation overhead
**Learning:** `kd_nearest` in `kdtree.cpp` performs 5 allocations per call (result set, result node, hyperrect, and 2 arrays). In high-frequency loops (like ICP), this overhead is significant.
**Action:** Implement specialized "nearest node" function that uses stack allocation for temporary structures and returns the node pointer directly, avoiding all dynamic allocations.

## 2024-10-24 - KDTree Data Storage
**Learning:** `src/kdtree.h` supports storing a `void* data` pointer in each node, which can be retrieved via `kd_res_item_data`.
**Action:** When using `kdtree` in this codebase, avoid external maps for associating data with nodes; store the data directly in the node.

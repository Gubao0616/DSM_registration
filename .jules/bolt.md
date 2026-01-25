## 2024-05-23 - ICP Optimization
**Learning:** `std::pow(x, 2.0)` is significantly slower than `x * x` in tight loops, and `std::sqrt` should be avoided for distance comparisons by using squared distances. Removing `std::unordered_map` lookups in favor of storing indices directly in pointers (via `intptr_t`) yielded a ~36% speedup in the legacy ICP implementation.
**Action:** Always check for `pow(x, 2)` and `sqrt` in distance calculations hot paths. Use `void*` user data fields in C-style libraries to avoid auxiliary map lookups.

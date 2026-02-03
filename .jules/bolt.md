## 2024-05-22 - [Optimizing ICP Loop]
**Learning:** `std::rand()` uses a global lock which can severely degrade performance in OpenMP parallel regions. Always check for thread-safety and lock contention when using standard library functions in parallel loops. Also, avoiding `sqrt` and `pow` in distance comparisons is a classic but highly effective optimization.
**Action:** Inspect parallel loops for hidden locks (like `rand()`, `new`, `malloc`) and algebraic simplifications.

## 2024-05-23 - kdtree allocation overhead
**Learning:** In tight loops like ICP registration, allocating result structures (like `kdres`) and helper nodes for every nearest neighbor search can be a massive bottleneck. The overhead of `malloc`/`free` dominates the actual computation time for simple distance checks.
**Action:** Use allocation-free interfaces (e.g., returning a node pointer directly) or reuse data structures across iterations when performing millions of queries.

# Segment Trees

A collection of solutions to algorithmic problems involving Segment Trees, implemented in C++.

This section focuses on data structures designed for efficient range queries and dynamic point or range updates over arrays in logarithmic time.

## Topics and Techniques

- **Standard Segment Tree** – point updates and range queries (sum, min, max, GCD, XOR).
- **Lazy Propagation** – efficient range updates and range queries using deferred updates.
- **Walk on Segment Tree** – binary searching directly on the tree in $O(\log N)$ time (e.g., finding the $k$-th element or first element greater than $X$).
- **Merge Sort Tree** – storing sorted subarrays in nodes to answer order-statistics and count queries in a range.
- **2D Segment Tree** – handling submatrix queries and updates on two-dimensional grids.
- **Persistent Segment Tree** – preserving previous versions of the tree after updates to query historical states.
- **Dynamic (Implicit) Segment Tree** – allocating nodes on the fly to handle large coordinate ranges without coordinate compression.
- **Segment Tree Beats** – handling complex range updates such as range `chmin`/`chmax` and range modulo.

## Language

- C++

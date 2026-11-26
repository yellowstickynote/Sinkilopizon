# Centroid Decomposition

**Type:** `CentroidDecomposition` · **Complexity:** build `O(n log n)`

## Overview

Builds the **centroid decomposition** of a tree: a recursive partition where each
level removes the centroid of every remaining component, producing a balanced
"centroid tree" of depth `O(log n)`. Commonly used for path/distance queries that
decompose over centroids. Nodes are 0-based.

## API

| Member | Effect |
|--------|--------|
| `CentroidDecomposition(adj)` | Build from an adjacency list `const vector<vector<int>>&` (rooted internally at 0). |
| `dad[u]` | Parent of `u` in the centroid tree (`-1` for the root centroid). |
| `operator[](u)` | Same as `dad[u]`. |

## Notes

- Takes the tree by **`const` reference** (`const vector<vector<int>>&`) without copying or mutating it.
- Uses `vis` (`vector<char>`) to mark removed centroids in `O(1)` instead of erasing edges.
- `sub` holds temporary subtree sizes computed during the build.

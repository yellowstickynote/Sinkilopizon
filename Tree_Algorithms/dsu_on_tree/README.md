# DSU on Tree

**Type: Offline Subtree Query | Complexity: O(n log n) time, O(n) space**

## Overview

DSU on Tree (also called the **small-to-large** or **heavy child** trick) answers offline subtree queries for all nodes in **O(n log n)** total time. The key insight is to avoid re-computing data for the **heavy child** (the child with the largest subtree) when visiting a node — the heavy child's accumulated data structure is *inherited*, while all light children's contributions are added and then cleared.

```
For each node v:
  1. Recurse into all light children, then clear their contribution.
  2. Recurse into the heavy child and KEEP its contribution.
  3. Manually add light children's subtrees + v itself.
  4. Record answer[v].
```

Each node is "added" at most O(log n) times (once per light edge on the path to root), giving O(n log n) total work.

## API

| Symbol | Description |
|---|---|
| `DsuOnTree(adj, color)` | Constructor. `adj` = rooted adjacency list (root = 0). `color[v]` = color of node v. |
| `solve()` | Runs the algorithm. Returns `ans` where `ans[v]` = number of distinct colors in the subtree rooted at v. |
| `ans[v]` | Distinct color count for subtree of v (populated after `solve()`). |
| `add(v, p)` | Internal: recursively adds subtree of v (parent p) to the current set. |
| `remove(v, p)` | Internal: recursively removes subtree of v from the current set. |
| `dfs_sz(v, p)` | Internal: computes subtree sizes and heavy children. |

## Notes

- Colors must be in range `[0, max_color]`. Re-map to `[0, K-1]` if needed.
- The concrete example tracks **distinct colors** via a frequency array. To answer a different subtree query, replace `add`/`remove`/the `ans[v]` assignment with your own data structure (e.g., a sorted set, a frequency map keyed by value, etc.).
- The tree is assumed to be rooted at node **0**. Pass a different root by calling `dfs_sz(root, -1)` and `dfs(root, -1, false)` manually.
- For **online** subtree queries or **dynamic** trees, see the Link-Cut Tree snippet instead.

### Generalizing to other problems

Replace the `freq` array and `cur_distinct` counter with any mergeable data structure:

```cpp
// Example: track maximum frequency instead of distinct count
void add(int v, int p) {
    cur_max = max(cur_max, ++freq[color[v]]);
    for (int u : adj[v]) if (u != p) add(u, v);
}
```

Common applications: distinct values, mode, k-th element, XOR sums, range queries projected onto subtrees.

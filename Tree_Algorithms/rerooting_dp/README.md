# Rerooting DP

**Type: Tree DP | Complexity: O(n) time, O(n) space**

## Overview

**Rerooting DP** (re-rooting technique) computes the answer for every possible root of a tree in **O(n)** using two DFS passes, avoiding the naive O(n²) approach of re-running a DP for each root separately.

```
Phase 1 — DFS from root 0 (bottom-up):
  Compute subtree-local values (down[v], sz[v]).

Phase 2 — DFS from root 0 (top-down):
  Propagate the "outside" contribution (up[v]) from parent to child.
  ans[v] = down[v] + up[v]
```

The concrete example solves the classic **sum of distances** problem: `ans[v]` = sum of distances from node v to every other node.

## API

| Symbol | Description |
|---|---|
| `RerootingDP(adj)` | Constructor. `adj` = unrooted adjacency list (internally roots at 0). |
| `solve()` | Runs both DFS passes. Returns `ans` where `ans[v]` = sum of distances from v. |
| `sz[v]` | Subtree size of v when rooted at 0 (populated after `solve()`). |
| `down[v]` | Sum of distances from v to all nodes in its subtree (populated after `solve()`). |
| `ans[v]` | Final answer for v as root (populated after `solve()`). |

## Notes

- The tree is treated as **unrooted**; the internal root (0) is arbitrary.
- **Re-rooting update rule (sum of distances):**
  When moving the root from `v` to child `u`:
  - `sz[u]` nodes each get 1 step closer → subtract `sz[u]`
  - `n - sz[u]` nodes each get 1 step farther → add `n - sz[u]`
  - `ans[u] = ans[v] - sz[u] + (n - sz[u])`

### Generalizing to other problems

Replace `down[v]`, `sz[v]`, and the transition rule to adapt to your problem:

| Problem | `down[v]` | Transition `ans[u]` from `ans[v]` |
|---|---|---|
| Sum of depths | `Σ depth(x)` for x in subtree | `ans[v] − sz[u] + (n − sz[u])` |
| Max depth | max dist to any node in subtree | combine down + up max |
| Subtree XOR | XOR of all values in subtree | XOR-based propagation |
| Weighted edges | weighted sum of distances | replace `sz[u]` with `w * sz[u]` |

For more complex aggregations (e.g., products, max), define `merge(parent_ans, child_contribution)` and `revert(parent_ans, child_contribution)` operators and apply them in phase 2.

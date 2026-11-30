# Tree Hashing (Rooted & Unrooted Isomorphism)

**Type:** `TreeHash` · **Complexity:** `O(n)` time and space (iterative)

## Overview

Order-independent randomized **tree isomorphism** hashing using SplitMix64 (`mix`) seeded once per program run. Each node sums the hashed subtrees of its children and mixes the result, making subtree hashes invariant to child ordering. For **unrooted trees**, canonicalizes by hashing from the tree's **1 or 2 centroids** and taking the minimum.

## API

| Member | Effect |
|--------|--------|
| `TreeHash::rooted_hashes(adj, root = 0)` | Returns `vector<u64>` of subtree hashes for every node when rooted at `root`. |
| `TreeHash::rooted_hash(adj, root = 0)` | Returns `u64` hash of the tree rooted at `root`. |
| `TreeHash::centroids(adj)` | Returns the 1 or 2 centroids of an unrooted tree in `O(n)`. |
| `TreeHash::unrooted_hash(adj)` | Canonical `u64` hash invariant under relabeling and re-rooting. |
| `TreeHash::same_rooted(a, ra, b, rb)` | Checks if rooted trees `(a, ra)` and `(b, rb)` are isomorphic. |
| `TreeHash::same_unrooted(a, b)` | Checks if unrooted trees `a` and `b` are isomorphic. |

## Notes

- All traversals are iterative (BFS order + reverse accumulation), so path graphs of length `10^6` will not overflow the stack.
- Uses a random per-run `seed()` shared across all calls, so hashes from different trees are comparable and resistant to anti-hash tests.
- All vertices are **0-based**; assumes `adj` represents a single valid tree.

# Link-Cut Tree (Dynamic Trees)

**Type:** `LinkCutTree` · **Complexity:** amortized `O(log n)` per operation, `O(n)` space

## Overview

Splay-based **Link-Cut Tree** supporting online forest connectivity (`link`, `cut`, `connected`, `find_root`, `make_root`) together with point value updates and path aggregate queries (`path_sum`). Uses **0-based** vertex IDs `0..n-1` externally while mapping `0` internally as the null sentinel.

## API

| Member | Effect |
|--------|--------|
| `LinkCutTree(n)` / `LinkCutTree(a)` | Initialize `n` isolated vertices (zero-initialized or from `vector<long long> a`). |
| `make_root(u)` | Make `u` the root of its represented tree. |
| `find_root(u)` | Root of `u`'s current represented tree. |
| `connected(u, v)` | Returns `true` if `u` and `v` belong to the same tree. |
| `link(u, v)` | Add edge `(u, v)`; returns `false` if already connected. |
| `cut(u, v)` | Remove edge `(u, v)`; returns `false` if edge `(u, v)` does not exist. |
| `set_val(u, v)` | Set vertex `u`'s weight to `v`. |
| `add_val(u, delta)` | Add `delta` to vertex `u`'s weight. |
| `path_sum(u, v)` | Sum of vertex weights along the path `u → v` (assumes `connected(u, v)`). |

## Customization

Edit `pull(x)` (marked `// customize`) to maintain other associative path aggregates (`max`, `min`, `xor`) or store non-commutative forward/reverse aggregates when direction matters across `flip(x)`.

## Notes

- `link` and `cut` safely guard against invalid merges (cycles) and missing edges.
- `path_sum(u, v)` assumes `u` and `v` are connected; check `connected(u, v)` first if uncertain.
- For **edge-weighted** dynamic trees, create an extra virtual vertex per edge (`n + m` vertices total) with vertex value equal to edge weight.

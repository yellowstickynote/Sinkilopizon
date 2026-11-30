# 2-Satisfiability (2-SAT)

**Type:** `TwoSat` · **Complexity:** `O(V + E)` where `V = 2n`, `E = 2 · #clauses`

## Overview

Solves systems of boolean 2-CNF clauses `(a ∨ b)` over `n` boolean variables `0..n-1` by constructing the implication graph (`¬a ⇒ b` and `¬b ⇒ a`) and finding strongly connected components via **Kosaraju's algorithm**. Variable `x` uses node `2*x`, and `¬x` uses node `2*x + 1`.

## API

| Member | Effect |
|--------|--------|
| `TwoSat(n)` | Initialize 2-SAT solver for `n` boolean variables `0 … n - 1`. |
| `implies(u, neg_u, v, neg_v)` | Add directed implication `(neg_u ? ¬u : u) ⇒ (neg_v ? ¬v : v)`. |
| `add_clause(u, neg_u, v, neg_v)` | Add clause `(neg_u ? ¬u : u) ∨ (neg_v ? ¬v : v)`. |
| `set_val(x, val)` | Force variable `x` to `val` (`true` or `false`). |
| `solve()` | Returns `true` and fills `assignment[0..n-1]` if satisfiable, `false` otherwise. |
| `assignment[i]` | Satisfying boolean value of variable `i` (valid when `solve()` returns `true`). |

## Common Encodings

```cpp
// At least one of (u, v):   add_clause(u, false, v, false)
// At most one of (u, v):    add_clause(u, true, v, true)     // ¬u ∨ ¬v
// Exactly one (u XOR v):    add_clause(u, false, v, false); add_clause(u, true, v, true);
// Equal (u == v):           implies(u, false, v, false); implies(v, false, u, false);
```

## Notes

- Satisfiable iff for every `i`, `comp[2*i] != comp[2*i + 1]`.
- For "at most one of `k` variables is true" constraints over large groups, use prefix-OR auxiliary variables so total edges remain `O(k)` instead of `O(k^2)`.

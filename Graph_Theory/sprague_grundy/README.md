# Sprague-Grundy Theorem

**Type:** Game Theory / Combinatorial Games  
**Complexity:** `mex` O(k log k), `compute_grundy` O(n · avg_moves), `nim_wins` O(n)

## Overview

The **Sprague-Grundy theorem** states that every impartial game (both players have the same moves available) is equivalent to a Nim pile of a certain size, called its **Grundy value** (or **nimber**). A position is a losing position (for the player to move) iff its Grundy value is 0.

For a **compound game** of independent sub-games, the first player wins iff the XOR of all sub-game Grundy values ≠ 0.

## API

| Function | Description |
|---|---|
| `mex(reachable)` | Minimum excludant: smallest non-negative integer not in `reachable` |
| `compute_grundy(n, moves)` | Memoized Grundy values for positions `0..n-1`; `moves[i]` = reachable positions from `i` |
| `nim_wins(piles)` | Returns `true` if the first player wins standard Nim with given pile sizes |
| `compound_game_wins(grundy_vals)` | Returns `true` if first player wins a compound game with given sub-game Grundy values |

## Notes

- **Terminal positions** (no moves available) have Grundy value **0** — they are losing positions.
- **Nim**: Grundy value of a pile of size `k` is `k` itself. First player wins iff XOR of all piles ≠ 0.
- **Cycle handling**: `compute_grundy` uses DFS with memoization; assumes the game graph is a **DAG** (no cycles). Modify to handle cycles (e.g., using sprague-grundy on infinite games) if needed.
- **Independent games**: XOR (`⊕`) of Grundy values — this is the core of the theorem.
- Common pattern: split a complex game into independent components, compute each Grundy value, then XOR.

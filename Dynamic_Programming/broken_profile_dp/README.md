# Broken Profile DP

**Type:** Dynamic Programming / Bitmask DP  
**Complexity:** O(n · m · 2^m) time, O(2^m) space

## Overview

**Broken Profile DP** solves tiling and grid-filling problems by processing cells one at a time (left-to-right, top-to-bottom) and maintaining a **profile bitmask** of which cells in the current column boundary are already occupied by tiles placed in earlier steps.

The classic application is counting the number of ways to tile an **n × m** grid with **1×2 dominoes** (also called the **domino tiling** problem).

> [!TIP]  
> Always orient the grid so that **m ≤ n** (the smaller dimension is `m`). The snippet auto-swaps. This minimizes the state space (2^m).

## API

| Function | Description |
|---|---|
| `tile_dominoes(n, m)` | Returns the number of ways to tile an n × m grid with 1×2 dominoes |

## Notes

- **State**: `dp[mask]` = number of valid partial tilings of all cells processed so far, where `mask` indicates which cells of the **current column** are pre-filled (by horizontal dominoes placed from the previous column).
- **Transitions** for each cell (col, row):
  - If cell is **pre-filled** (`mask` has the bit set): clear the bit and move on.
  - If cell is **empty**: place a **horizontal domino** (mark this cell for the next column) OR place a **vertical domino** (mark the cell below in the same column, if free).
- **Base case**: `dp[0] = 1` (empty grid, no pre-filled cells).
- **Answer**: `dp[0]` after processing all cells — the profile must be clear (no dangling horizontal dominoes).
- **Odd n×m**: impossible to tile, returns 0.
- Extendable to: L-shaped trominoes, 1×3 tiles, colored tilings, obstacles — replace the `transition` logic in the template struct.
- Known values: 2×n has `fib(n+1)` tilings; 4×n has a closed form. Use this DP for arbitrary small m.

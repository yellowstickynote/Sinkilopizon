// Broken Profile DP: count tilings of an n x m grid with 1x2 dominoes
// State: a bitmask of m bits representing which cells in the current column
//        are already "pre-filled" by a horizontal domino placed in the previous step.
// Transitions: for each cell (row by row), either:
//   - place a vertical domino (fills current and next row in same column), or
//   - extend / leave a horizontal domino
// Time:  O(n * m * 2^m)   Space: O(2^m)
// Works best when m <= 10 (or n <= 10, then swap dims)
long long tile_dominoes(int n, int m) {
    if ((long long)n * m % 2 != 0) return 0; // odd cells → impossible
    if (n < m) return tile_dominoes(m, n);    // ensure m <= n for efficiency

    // dp[mask] = ways to fill grid up to current cell with outgoing profile = mask
    vector<long long> dp(1 << m, 0);
    dp[0] = 1; // empty grid, no cells pre-filled

    // Process cells left-to-right, top-to-bottom
    for (int col = 0; col < n; ++col) {
        for (int row = 0; row < m; ++row) {
            vector<long long> ndp(1 << m, 0);
            int cur_bit = 1 << row;
            for (int mask = 0; mask < (1 << m); ++mask) {
                if (!dp[mask]) continue;
                bool pre_filled = (mask >> row) & 1;
                if (pre_filled) {
                    // Cell already filled by a horizontal domino from previous column
                    // Just pass through — clear this bit
                    ndp[mask ^ cur_bit] += dp[mask];
                } else {
                    // Option 1: place a horizontal domino extending into next column
                    ndp[mask | cur_bit] += dp[mask];
                    // Option 2: place a vertical domino (needs row+1 to be free too)
                    if (row + 1 < m && !((mask >> (row + 1)) & 1)) {
                        ndp[mask | (cur_bit << 1)] += dp[mask];
                    }
                }
            }
            dp = ndp;
        }
    }
    return dp[0]; // all columns fully filled, no dangling horizontal dominoes
}

// ─── General broken-profile template ─────────────────────────────────────────
// Extend this for other tile shapes or additional constraints.
// 
// struct BrokenProfile {
//     int n, m;
//     vector<long long> dp; // size 2^m
//
//     BrokenProfile(int n, int m) : n(n), m(m), dp(1 << m, 0) { dp[0] = 1; }
//
//     void transition(int col, int row) {
//         // Define custom transitions here for your tile set
//     }
//
//     long long solve() {
//         for (int col = 0; col < n; ++col)
//             for (int row = 0; row < m; ++row)
//                 transition(col, row);
//         return dp[0];
//     }
// };

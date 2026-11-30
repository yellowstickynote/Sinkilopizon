template <class T = long long>
struct BIT2D {
    int n, m;
    vector<vector<T>> bit;

    BIT2D(int n = 0, int m = 0) : n(n), m(m), bit(n + 1, vector<T>(m + 1, 0)) {}

    BIT2D(const vector<vector<T>>& grid)
        : n((int)grid.size()), m(grid.empty() ? 0 : (int)grid[0].size()),
          bit(n + 1, vector<T>(m + 1, 0)) {
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++)
                bit[i][j] = grid[i - 1][j - 1];
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                int nj = j + (j & -j);
                if (nj <= m) bit[i][nj] += bit[i][j];
            }
        }
        for (int i = 1; i <= n; i++) {
            int ni = i + (i & -i);
            if (ni <= n) {
                for (int j = 1; j <= m; j++)
                    bit[ni][j] += bit[i][j];
            }
        }
    }

    void add(int r, int c, T val) {
        for (int i = r + 1; i <= n; i += i & -i)
            for (int j = c + 1; j <= m; j += j & -j)
                bit[i][j] += val;
    }

    T pref(int r, int c) const {
        if (r < 0 || c < 0) return 0;
        r = min(r, n - 1);
        c = min(c, m - 1);
        T res = 0;
        for (int i = r + 1; i > 0; i -= i & -i)
            for (int j = c + 1; j > 0; j -= j & -j)
                res += bit[i][j];
        return res;
    }

    T query(int r1, int c1, int r2, int c2) const {
        if (r1 > r2 || c1 > c2) return 0;
        return pref(r2, c2) - pref(r1 - 1, c2) - pref(r2, c1 - 1) + pref(r1 - 1, c1 - 1);
    }
};

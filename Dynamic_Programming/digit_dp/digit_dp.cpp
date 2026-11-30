// Digit DP: count integers in [L, R] satisfying a digit rule
// Example rule (marked // customize): digit sum == target
// Complexity: O(digits * max_state * 10)

struct DigitDP {
    string s;
    int n, target;
    vector<vector<vector<long long>>> memo; // [pos][started][state]

    DigitDP(int target = 0) : target(target) {}

    long long dfs(int pos, int tight, int started, int state) {
        if (pos == n) return state == target ? 1 : 0; // customize
        if (!tight && memo[pos][started][state] != -1)
            return memo[pos][started][state];

        int lim = tight ? (s[pos] - '0') : 9;
        long long res = 0;
        for (int d = 0; d <= lim; d++) {
            int ntight = tight && (d == lim);
            int nstarted = started || (d > 0);
            int nstate = state + d; // customize
            if (nstate > target) continue; // customize pruning
            res += dfs(pos + 1, ntight, nstarted, nstate);
        }
        if (!tight) memo[pos][started][state] = res;
        return res;
    }

    long long solve_upto(const string& num) {
        s = num;
        n = (int)s.size();
        memo.assign(n, vector<vector<long long>>(2, vector<long long>(target + 1, -1)));
        return dfs(0, 1, 0, 0);
    }

    long long solve_upto(long long x) {
        if (x < 0) return 0;
        return solve_upto(to_string(x));
    }

    long long solve_range(long long l, long long r) {
        if (l > r) return 0;
        return solve_upto(r) - solve_upto(l - 1);
    }

    static string dec_one(string x) {
        int i = (int)x.size() - 1;
        while (i >= 0 && x[i] == '0') x[i--] = '9';
        if (i < 0) return "";
        x[i]--;
        return x;
    }

    long long solve_range(const string& l, const string& r) {
        long long ans = solve_upto(r);
        if (l != "0") ans -= solve_upto(dec_one(l));
        return ans;
    }
};

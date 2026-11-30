struct Manacher {
    int n;
    vector<int> p, q; // p[i]: odd radius at i, q[i]: even radius starting between i-1 and i

    // p[i] = max r s.t. s[i-r..i+r] is a palindrome  (0 <= r, so p[i] >= 0)
    // q[i] = max r s.t. s[i-r..i-1] | s[i..i+r-1] is a palindrome  (q[0] = 0 by convention)
    Manacher(const string& s) : n(s.size()), p(s.size(), 0), q(s.size(), 0) {
        // Odd palindromes
        for (int i = 0, l = 0, r = -1; i < n; i++) {
            int k = (i > r) ? 0 : min(p[l + r - i], r - i);
            while (i - k - 1 >= 0 && i + k + 1 < n && s[i - k - 1] == s[i + k + 1]) k++;
            p[i] = k;
            if (i + k > r) { l = i - k; r = i + k; }
        }
        // Even palindromes (q[i] = radius for even palindrome centered between i-1 and i)
        for (int i = 0, l = 0, r = -1; i < n; i++) {
            int k = (i > r) ? 0 : min(q[l + r - i + 1], r - i + 1);
            while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) k++;
            q[i] = k;
            if (k > 0 && i + k - 1 > r) { l = i - k; r = i + k - 1; }
        }
    }

    // Is s[l..r] a palindrome? (0-based, inclusive)
    bool is_palindrome(int l, int r) const {
        if (l > r) return true;
        int len = r - l + 1;
        if (len & 1) {
            int c = (l + r) / 2;
            return p[c] >= (r - c);
        } else {
            int c = (l + r + 1) / 2;
            return q[c] >= (r - c + 1);
        }
    }

    // longest palindromic substring -> {start, length}
    pair<int,int> longest() const {
        if (n == 0) return {0, 0};
        int best_len = 1, best_start = 0;
        // Odd
        for (int i = 0; i < n; i++) {
            int len = 2 * p[i] + 1;
            if (len > best_len) { best_len = len; best_start = i - p[i]; }
        }
        // Even
        for (int i = 1; i < n; i++) {
            int len = 2 * q[i];
            if (len > best_len) { best_len = len; best_start = i - q[i]; }
        }
        return {best_start, best_len};
    }
};

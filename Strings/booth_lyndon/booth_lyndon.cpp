// Lexicographically smallest cyclic rotation (Booth's & Duval's algorithms)
// and Duval's Lyndon factorization in O(n). Works on string / string_view or vector<T>.

template <class C>
int min_rotation_seq(const C& s) {
    int n = (int)s.size();
    if (n == 0) return 0;
    auto at = [&](int idx) { return s[idx >= n ? idx - n : idx]; };
    vector<int> f(2 * n, -1);
    int k = 0;
    for (int j = 1; j < 2 * n; j++) {
        auto sj = at(j);
        int i = f[j - k - 1];
        while (i != -1 && sj != at(k + i + 1)) {
            if (sj < at(k + i + 1)) k = j - i - 1;
            i = f[i];
        }
        if (sj != at(k + i + 1)) {
            if (sj < at(k)) k = j;
            f[j - k] = -1;
        } else {
            f[j - k] = i + 1;
        }
    }
    return k >= n ? k - n : k;
}

inline int min_rotation(string_view s) { return min_rotation_seq(s); }
template <class T> int min_rotation(const vector<T>& s) { return min_rotation_seq(s); }

// Duval's Lyndon factorization: splits s into non-increasing Lyndon words [l, r]
template <class C>
vector<pair<int, int>> duval_ranges_seq(const C& s) {
    int n = (int)s.size(), i = 0;
    vector<pair<int, int>> res;
    while (i < n) {
        int j = i + 1, k = i;
        while (j < n && s[k] <= s[j]) {
            if (s[k] < s[j]) k = i;
            else k++;
            j++;
        }
        while (i <= k) {
            res.push_back({i, i + (j - k) - 1});
            i += j - k;
        }
    }
    return res;
}

inline vector<pair<int, int>> duval_ranges(string_view s) { return duval_ranges_seq(s); }
template <class T> vector<pair<int, int>> duval_ranges(const vector<T>& s) { return duval_ranges_seq(s); }

inline vector<string> duval(string_view s) {
    vector<string> res;
    for (auto [l, r] : duval_ranges(s))
        res.emplace_back(s.substr(l, r - l + 1));
    return res;
}

// O(n) time, O(1) extra space smallest cyclic rotation start index via Duval
template <class C>
int min_rotation_duval_seq(const C& s) {
    int n = (int)s.size();
    if (n == 0) return 0;
    auto at = [&](int idx) { return s[idx >= n ? idx - n : idx]; };
    int i = 0, ans = 0;
    while (i < n) {
        ans = i;
        int j = i + 1, k = i;
        while (j < 2 * n && at(k) <= at(j)) {
            if (at(k) < at(j)) k = i;
            else k++;
            j++;
        }
        while (i <= k) i += j - k;
    }
    return ans;
}

inline int min_rotation_duval(string_view s) { return min_rotation_duval_seq(s); }
template <class T> int min_rotation_duval(const vector<T>& s) { return min_rotation_duval_seq(s); }

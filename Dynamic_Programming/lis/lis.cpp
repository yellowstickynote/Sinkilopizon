// Longest Increasing Subsequence (O(n log n))
// strict = true: strictly increasing (<)
// strict = false: non-decreasing (<=)

template <class T>
int lis_length(const vector<T>& a, bool strict = true) {
    vector<T> tails;
    for (const T& x : a) {
        auto it = strict ? lower_bound(tails.begin(), tails.end(), x)
                         : upper_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) tails.push_back(x);
        else *it = x;
    }
    return (int)tails.size();
}

template <class T>
vector<int> lis_indices(const vector<T>& a, bool strict = true) {
    int n = (int)a.size();
    vector<T> tails;
    vector<int> tails_idx, parent(n, -1);
    for (int i = 0; i < n; i++) {
        auto it = strict ? lower_bound(tails.begin(), tails.end(), a[i])
                         : upper_bound(tails.begin(), tails.end(), a[i]);
        int pos = (int)(it - tails.begin());
        if (it == tails.end()) {
            tails.push_back(a[i]);
            tails_idx.push_back(i);
        } else {
            *it = a[i];
            tails_idx[pos] = i;
        }
        if (pos > 0) parent[i] = tails_idx[pos - 1];
    }
    if (tails_idx.empty()) return {};
    vector<int> res;
    for (int cur = tails_idx.back(); cur != -1; cur = parent[cur])
        res.push_back(cur);
    reverse(res.begin(), res.end());
    return res;
}

template <class T>
vector<T> lis_sequence(const vector<T>& a, bool strict = true) {
    vector<int> idx = lis_indices(a, strict);
    vector<T> res;
    res.reserve(idx.size());
    for (int i : idx) res.push_back(a[i]);
    return res;
}

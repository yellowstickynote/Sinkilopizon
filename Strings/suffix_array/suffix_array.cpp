struct SuffixArray {
    int n;
    string s;
    vector<int> sa, rank_, lcp;

    SuffixArray(const string& s) : s(s), n(s.size()), sa(s.size()), rank_(s.size()), lcp(s.size(), 0) {
        build_sa();
        build_lcp();
    }

    void build_sa() {
        iota(sa.begin(), sa.end(), 0);
        rank_.assign(s.begin(), s.end());
        vector<int> tmp(n);

        for (int gap = 1; gap < n; gap <<= 1) {
            auto cmp = [&](int a, int b) {
                if (rank_[a] != rank_[b]) return rank_[a] < rank_[b];
                int ra = a + gap < n ? rank_[a + gap] : -1;
                int rb = b + gap < n ? rank_[b + gap] : -1;
                return ra < rb;
            };
            sort(sa.begin(), sa.end(), cmp);
            tmp[sa[0]] = 0;
            for (int i = 1; i < n; i++)
                tmp[sa[i]] = tmp[sa[i - 1]] + (cmp(sa[i - 1], sa[i]) ? 1 : 0);
            rank_ = tmp;
            if (rank_[sa[n - 1]] == n - 1) break;
        }
    }

    // Kasai's algorithm — lcp[i] = LCP(sa[i], sa[i-1])
    void build_lcp() {
        vector<int> inv(n);
        for (int i = 0; i < n; i++) inv[sa[i]] = i;
        int h = 0;
        for (int i = 0; i < n; i++) {
            if (inv[i] > 0) {
                int j = sa[inv[i] - 1];
                while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
                lcp[inv[i]] = h;
                if (h > 0) h--;
            }
        }
        rank_ = inv; // rank_[i] = position of suffix i in SA
    }

    // Total number of distinct substrings
    long long count_distinct_substrings() const {
        long long total = (long long)n * (n + 1) / 2;
        for (int i = 1; i < n; i++) total -= lcp[i];
        return total;
    }

    // 1-indexed k-th distinct substring (lexicographic order)
    string kth_substring(long long k) const {
        for (int i = 0; i < n; i++) {
            long long avail = (n - sa[i]) - (i > 0 ? lcp[i] : 0);
            if (k <= avail)
                return s.substr(sa[i] + (i > 0 ? lcp[i] : 0), k);
            k -= avail;
        }
        return ""; // k out of range
    }

    // Longest common substring between s and t
    string longest_common_substring(const string& t) const {
        int sn = (int)s.size();
        string combined = s + '#' + t;
        SuffixArray sa2(combined);
        int best_len = 0, best_pos = 0;
        int m = (int)combined.size();
        for (int i = 1; i < m; i++) {
            int u = sa2.sa[i - 1], v = sa2.sa[i];
            bool u_in_s = u < sn, v_in_s = v < sn;
            if (u_in_s != v_in_s && sa2.lcp[i] > best_len) {
                best_len = sa2.lcp[i];
                best_pos = u_in_s ? u : v;
            }
        }
        return s.substr(best_pos, best_len);
    }
};

struct SuffixAutomaton {
    struct State {
        int len, link;
        int next[26];
        State() : len(0), link(-1) { fill(next, next + 26, -1); }
    };

    vector<State> st;
    vector<long long> occ;
    int last;

    SuffixAutomaton() {
        st.emplace_back();   // initial state (index 0)
        occ.push_back(0);
        last = 0;
    }

    void extend(char c) {
        int ch = c - 'a';
        // Check if transition already exists (idempotent for repeated calls)
        if (st[last].next[ch] != -1) {
            int q = st[last].next[ch];
            if (st[q].len == st[last].len + 1) {
                last = q;
                occ[last]++;
                return;
            }
            int clone = st.size();
            st.push_back(st[q]);
            occ.push_back(0);
            st[clone].len = st[last].len + 1;
            for (int p = last; p != -1 && st[p].next[ch] == q; p = st[p].link)
                st[p].next[ch] = clone;
            st[q].link = clone;
            last = clone;
            occ[last]++;
            return;
        }
        int cur = st.size();
        st.emplace_back();
        occ.push_back(1);
        st[cur].len = st[last].len + 1;
        int p = last;
        while (p != -1 && st[p].next[ch] == -1) {
            st[p].next[ch] = cur;
            p = st[p].link;
        }
        if (p == -1) {
            st[cur].link = 0;
        } else {
            int q = st[p].next[ch];
            if (st[q].len == st[p].len + 1) {
                st[cur].link = q;
            } else {
                int clone = st.size();
                st.push_back(st[q]);
                occ.push_back(0);
                st[clone].len = st[p].len + 1;
                while (p != -1 && st[p].next[ch] == q) {
                    st[p].next[ch] = clone;
                    p = st[p].link;
                }
                st[q].link = clone;
                st[cur].link = clone;
            }
        }
        last = cur;
    }

    int size() const { return (int)st.size(); }

    // Number of distinct non-empty substrings
    // = sum over all states (except initial) of (len[v] - len[link[v]])
    long long count_distinct_substrings() const {
        long long res = 0;
        for (int i = 1; i < (int)st.size(); i++)
            res += st[i].len - st[st[i].link].len;
        return res;
    }

    // Occurrences of each state's strings (endpos size) propagated up the suffix-link tree.
    vector<long long> count_occurrences() const {
        int sz = st.size();
        vector<long long> cnt = occ;
        vector<int> order(sz);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b){ return st[a].len > st[b].len; });
        for (int v : order)
            if (st[v].link >= 0)
                cnt[st[v].link] += cnt[v];
        return cnt;
    }
};

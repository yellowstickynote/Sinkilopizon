// Palindromic Tree (Eertree)
// Node 0: root of length -1, Node 1: root of length 0. Real palindromes are nodes >= 2.
// Complexity: O(n) amortized time, O(n * sigma) space.

struct PalindromicTree {
    struct Node {
        int len, link, depth;
        long long occ;
        vector<int> next;
        Node(int len = 0, int link = 0, int sigma = 26)
            : len(len), link(link), depth(0), occ(0), next(sigma, 0) {}
    };

    int sigma, norm, last;
    long long total_pal = 0;
    vector<int> text;
    vector<Node> nodes;

    PalindromicTree(int sigma = 26, int norm = 'a')
        : sigma(sigma), norm(norm), last(1), text(1, -1) {
        nodes.emplace_back(-1, 0, sigma); // node 0: len -1
        nodes.emplace_back(0, 0, sigma);  // node 1: len 0
    }

    PalindromicTree(string_view s, int sigma = 26, int norm = 'a')
        : PalindromicTree(sigma, norm) {
        for (unsigned char c : s) extend(c);
    }

    template <class T>
    PalindromicTree(const vector<T>& s, int sigma = 26, int norm = 'a')
        : PalindromicTree(sigma, norm) {
        for (const T& c : s) extend(c);
    }

    int get_link(int v, int pos) const {
        while (text[pos - 1 - nodes[v].len] != text[pos])
            v = nodes[v].link;
        return v;
    }

    int extend(int c) {
        int ch = c - norm;
        text.push_back(ch);
        int pos = (int)text.size() - 1;
        int cur = get_link(last, pos);
        if (!nodes[cur].next[ch]) {
            int nw = (int)nodes.size();
            nodes.emplace_back(nodes[cur].len + 2, 0, sigma);
            if (nodes[nw].len == 1) {
                nodes[nw].link = 1;
            } else {
                int lnk = get_link(nodes[cur].link, pos);
                nodes[nw].link = nodes[lnk].next[ch];
            }
            nodes[nw].depth = nodes[nodes[nw].link].depth + 1;
            nodes[cur].next[ch] = nw;
        }
        last = nodes[cur].next[ch];
        nodes[last].occ++;
        total_pal += nodes[last].depth;
        return last;
    }

    int distinct_count() const { return (int)nodes.size() - 2; }

    long long total_count() const { return total_pal; }

    int max_len() const {
        int mx = 0;
        for (int i = 2; i < (int)nodes.size(); i++)
            mx = max(mx, nodes[i].len);
        return mx;
    }

    // Returns total occurrences of each node's palindrome (valid for nodes 2..nodes.size()-1)
    vector<long long> count_occurrences() const {
        vector<long long> res(nodes.size());
        for (int i = 0; i < (int)nodes.size(); i++) res[i] = nodes[i].occ;
        for (int i = (int)nodes.size() - 1; i >= 2; i--)
            res[nodes[i].link] += res[i];
        return res;
    }
};

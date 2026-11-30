// Prefix Trie for strings or integer sequences
// Symbols must lie in [norm, norm + sigma). Default: lowercase 'a'..'z'.

struct Trie {
    struct Node {
        int pass = 0, end = 0;
        vector<int> next;
        Node(int sigma) : next(sigma, -1) {}
    };

    int sigma, norm;
    vector<Node> nodes;

    Trie(int sigma = 26, int norm = 'a') : sigma(sigma), norm(norm) {
        nodes.emplace_back(sigma);
    }

    template <class C>
    void insert_seq(const C& s) {
        int u = 0;
        nodes[u].pass++;
        for (auto c : s) {
            int ch = (int)c - norm;
            if (nodes[u].next[ch] == -1) {
                nodes[u].next[ch] = (int)nodes.size();
                nodes.emplace_back(sigma);
            }
            u = nodes[u].next[ch];
            nodes[u].pass++;
        }
        nodes[u].end++;
    }

    template <class C>
    int find_node(const C& s) const {
        int u = 0;
        for (auto c : s) {
            int ch = (int)c - norm;
            if (ch < 0 || ch >= sigma || nodes[u].next[ch] == -1) return -1;
            u = nodes[u].next[ch];
        }
        return u;
    }

    template <class C>
    bool erase_seq(const C& s) {
        int end_u = find_node(s);
        if (end_u == -1 || nodes[end_u].end == 0) return false;
        int u = 0;
        nodes[u].pass--;
        for (auto c : s) {
            u = nodes[u].next[(int)c - norm];
            nodes[u].pass--;
        }
        nodes[u].end--;
        return true;
    }

    void insert(string_view s) { insert_seq(s); }
    template <class T> void insert(const vector<T>& s) { insert_seq(s); }

    int count_exact(string_view s) const { int u = find_node(s); return u == -1 ? 0 : nodes[u].end; }
    template <class T> int count_exact(const vector<T>& s) const { int u = find_node(s); return u == -1 ? 0 : nodes[u].end; }

    int count_prefix(string_view p) const { int u = find_node(p); return u == -1 ? 0 : nodes[u].pass; }
    template <class T> int count_prefix(const vector<T>& p) const { int u = find_node(p); return u == -1 ? 0 : nodes[u].pass; }

    bool contains(string_view s) const { return count_exact(s) > 0; }
    template <class T> bool contains(const vector<T>& s) const { return count_exact(s) > 0; }

    bool starts_with(string_view p) const { return count_prefix(p) > 0; }
    template <class T> bool starts_with(const vector<T>& p) const { return count_prefix(p) > 0; }

    bool erase(string_view s) { return erase_seq(s); }
    template <class T> bool erase(const vector<T>& s) { return erase_seq(s); }
};

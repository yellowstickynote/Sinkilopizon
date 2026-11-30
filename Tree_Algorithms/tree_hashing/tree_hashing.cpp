// Randomized Tree Hashing (Rooted & Unrooted Tree Isomorphism)
// Complexity: O(n) time and space (iterative DFS, safe for deep trees).

struct TreeHash {
    using u64 = unsigned long long;

    static u64 seed() {
        static const u64 s = [] {
            mt19937_64 rng{random_device{}()};
            return rng() | 1ULL;
        }();
        return s;
    }

    static u64 mix(u64 x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }

    // Returns subtree hash h[v] for every vertex v when rooted at `root`
    static vector<u64> rooted_hashes(const vector<vector<int>>& adj, int root = 0) {
        int n = (int)adj.size();
        if (n == 0) return {};
        vector<int> parent(n, -1), order;
        order.reserve(n);
        order.push_back(root);
        for (int i = 0; i < (int)order.size(); i++) {
            int u = order[i];
            for (int v : adj[u]) {
                if (v != parent[u]) {
                    parent[v] = u;
                    order.push_back(v);
                }
            }
        }
        vector<u64> h(n, seed());
        for (int i = n - 1; i >= 0; i--) {
            int u = order[i];
            h[u] = mix(h[u]);
            if (parent[u] != -1)
                h[parent[u]] += h[u];
        }
        return h;
    }

    static u64 rooted_hash(const vector<vector<int>>& adj, int root = 0) {
        if (adj.empty()) return 0;
        return rooted_hashes(adj, root)[root];
    }

    // Finds the 1 or 2 centroids of an unrooted tree in O(n)
    static vector<int> centroids(const vector<vector<int>>& adj) {
        int n = (int)adj.size();
        if (n == 0) return {};
        vector<int> parent(n, -1), sz(n, 1), order;
        order.reserve(n);
        order.push_back(0);
        for (int i = 0; i < (int)order.size(); i++) {
            int u = order[i];
            for (int v : adj[u]) {
                if (v != parent[u]) {
                    parent[v] = u;
                    order.push_back(v);
                }
            }
        }
        vector<int> res;
        for (int i = n - 1; i >= 0; i--) {
            int u = order[i];
            int max_part = n - sz[u];
            for (int v : adj[u]) {
                if (v != parent[u]) max_part = max(max_part, sz[v]);
            }
            if (max_part * 2 <= n) res.push_back(u);
            if (parent[u] != -1) sz[parent[u]] += sz[u];
        }
        return res;
    }

    static u64 unrooted_hash(const vector<vector<int>>& adj) {
        if (adj.empty()) return 0;
        u64 best = ~0ULL;
        for (int c : centroids(adj))
            best = min(best, rooted_hash(adj, c));
        return best;
    }

    static bool same_rooted(const vector<vector<int>>& a, int ra,
                            const vector<vector<int>>& b, int rb) {
        return a.size() == b.size() && rooted_hash(a, ra) == rooted_hash(b, rb);
    }

    static bool same_unrooted(const vector<vector<int>>& a,
                              const vector<vector<int>>& b) {
        return a.size() == b.size() && unrooted_hash(a) == unrooted_hash(b);
    }
};

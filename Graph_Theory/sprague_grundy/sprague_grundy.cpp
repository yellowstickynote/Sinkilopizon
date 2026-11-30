// Minimum Excludant (mex): smallest non-negative integer not in the set
int mex(const vector<int>& reachable) {
    unordered_set<int> s(reachable.begin(), reachable.end());
    int m = 0;
    while (s.count(m)) ++m;
    return m;
}

// Compute Grundy (nim) values for all positions 0..n-1
// moves[i] = list of positions reachable from position i in one move
// Terminal positions (moves[i] empty) have Grundy value 0
vector<int> compute_grundy(int n, const vector<vector<int>>& moves) {
    vector<int> g(n, -1);
    function<int(int)> grundy = [&](int pos) -> int {
        if (g[pos] != -1) return g[pos];
        vector<int> reachable;
        reachable.reserve(moves[pos].size());
        for (int nxt : moves[pos])
            reachable.push_back(grundy(nxt));
        return g[pos] = mex(reachable);
    };
    for (int i = 0; i < n; ++i)
        if (g[i] == -1) grundy(i);
    return g;
}

// Nim game: first player wins iff XOR of all pile sizes != 0
bool nim_wins(const vector<int>& piles) {
    int xorSum = 0;
    for (int p : piles) xorSum ^= p;
    return xorSum != 0;
}

// XOR of Grundy values for a compound game of independent sub-games
// grundy_vals[i] = Grundy value of the i-th independent sub-game
// First player wins iff XOR != 0 (Sprague-Grundy theorem)
bool compound_game_wins(const vector<int>& grundy_vals) {
    int xorSum = 0;
    for (int g : grundy_vals) xorSum ^= g;
    return xorSum != 0;
}

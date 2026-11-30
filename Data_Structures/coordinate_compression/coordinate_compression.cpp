template <class T = long long>
struct CoordinateCompression {
    vector<T> vals;

    CoordinateCompression() = default;
    CoordinateCompression(vector<T> v) : vals(move(v)) { build(); }

    void add(const T& x) { vals.push_back(x); }

    void build() {
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
    }

    int get(const T& x) const {
        return (int)(lower_bound(vals.begin(), vals.end(), x) - vals.begin());
    }

    bool contains(const T& x) const {
        return binary_search(vals.begin(), vals.end(), x);
    }

    const T& original(int id) const { return vals[id]; }

    int size() const { return (int)vals.size(); }

    vector<int> compress(const vector<T>& v) const {
        vector<int> res(v.size());
        for (int i = 0; i < (int)v.size(); i++) res[i] = get(v[i]);
        return res;
    }
};

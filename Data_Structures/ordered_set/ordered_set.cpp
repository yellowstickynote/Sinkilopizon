#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;

template <class T, class Comp = less<T>>
using ordered_set = tree<T, null_type, Comp, rb_tree_tag, tree_order_statistics_node_update>;

template <class K, class V, class Comp = less<K>>
using ordered_map = tree<K, V, Comp, rb_tree_tag, tree_order_statistics_node_update>;

template <class T>
struct OrderedMultiset {
    ordered_set<pair<T, int>> st;
    int uid = 0;

    void insert(const T& x) { st.insert({x, uid++}); }

    bool erase_one(const T& x) {
        auto it = st.lower_bound({x, 0});
        if (it == st.end() || it->first != x) return false;
        st.erase(it);
        return true;
    }

    int order_of_key(const T& x) const { return (int)st.order_of_key({x, 0}); }

    int count(const T& x) const {
        return (int)(st.order_of_key({x, uid}) - st.order_of_key({x, 0}));
    }

    bool contains(const T& x) const {
        auto it = st.lower_bound({x, 0});
        return it != st.end() && it->first == x;
    }

    const T& find_by_order(int k) const { return st.find_by_order(k)->first; }

    int size() const { return (int)st.size(); }
    bool empty() const { return st.empty(); }
    void clear() { st.clear(); uid = 0; }
};

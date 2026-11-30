// Ternary Search
// Find minimum or maximum of a unimodal function over integers [lo, hi] or reals

// Ternary search for minimum of unimodal (convex) function on integers [lo, hi]
// f must have exactly one minimum; works when f is strictly unimodal
template<class F>
long long ternary_search_min(long long lo, long long hi, F f) {
    while (hi - lo > 2) {
        long long m1 = lo + (hi - lo) / 3;
        long long m2 = hi - (hi - lo) / 3;
        if (f(m1) < f(m2)) hi = m2;
        else lo = m1;
    }
    long long best = lo;
    for (long long x = lo + 1; x <= hi; x++)
        if (f(x) < f(best)) best = x;
    return best;
}

// Ternary search for maximum of unimodal (concave) function on integers [lo, hi]
template<class F>
long long ternary_search_max(long long lo, long long hi, F f) {
    while (hi - lo > 2) {
        long long m1 = lo + (hi - lo) / 3;
        long long m2 = hi - (hi - lo) / 3;
        if (f(m1) > f(m2)) hi = m2;
        else lo = m1;
    }
    long long best = lo;
    for (long long x = lo + 1; x <= hi; x++)
        if (f(x) > f(best)) best = x;
    return best;
}

// Real-valued ternary search for minimum of unimodal function on [lo, hi]
// Uses fixed number of iterations; 200 iterations gives ~1e-30 precision
template<class F>
double ternary_search_real(double lo, double hi, F f, int iters = 200) {
    for (int i = 0; i < iters; i++) {
        double m1 = lo + (hi - lo) / 3.0;
        double m2 = hi - (hi - lo) / 3.0;
        if (f(m1) < f(m2)) hi = m2;
        else lo = m1;
    }
    return (lo + hi) / 2.0;
}

// Real-valued ternary search for maximum of unimodal function on [lo, hi]
template<class F>
double ternary_search_real_max(double lo, double hi, F f, int iters = 200) {
    for (int i = 0; i < iters; i++) {
        double m1 = lo + (hi - lo) / 3.0;
        double m2 = hi - (hi - lo) / 3.0;
        if (f(m1) > f(m2)) hi = m2;
        else lo = m1;
    }
    return (lo + hi) / 2.0;
}

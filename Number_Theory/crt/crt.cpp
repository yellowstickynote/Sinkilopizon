// Chinese Remainder Theorem
// crt(r1, m1, r2, m2): solve x ≡ r1 (mod m1), x ≡ r2 (mod m2)
// Returns {r, m} where x ≡ r (mod m), or {0, -1} if no solution
// Works for non-coprime moduli (general CRT)

pair<long long, long long> ext_gcd(long long a, long long b, long long &x, long long &y) {
    if (b == 0) { x = 1; y = 0; return {a, 0}; }
    long long x1, y1;
    auto [g, _] = ext_gcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return {g, 0};
}

// Merge two congruences: x ≡ r1 (mod m1), x ≡ r2 (mod m2)
// Returns {r, m} such that x ≡ r (mod m), or {0, -1} on no solution
pair<long long, long long> crt(long long r1, long long m1, long long r2, long long m2) {
    long long p, q;
    long long g = ext_gcd(m1, m2, p, q).first;
    if ((r2 - r1) % g != 0) return {0, -1};
    long long lcm = m1 / g * m2;
    // x = r1 + m1 * t, need m1*t ≡ (r2-r1) (mod m2)
    // t = p * (r2-r1)/g   mod (m2/g)
    long long m2g = m2 / g;
    // Use __int128 to avoid overflow during multiplication
    long long t = (__int128)p % m2g * (((r2 - r1) / g) % m2g) % m2g;
    if (t < 0) t += m2g;
    long long r = ((__int128)r1 + (__int128)m1 * t) % lcm;
    if (r < 0) r += lcm;
    return {r, lcm};
}

// Combine multiple congruences: each pair is {remainder, modulus}
// Returns {r, m} such that x ≡ r (mod m), or {0, -1} on no solution
pair<long long, long long> crt(vector<pair<long long, long long>> congruences) {
    long long r = 0, m = 1;
    for (auto [ri, mi] : congruences) {
        auto [nr, nm] = crt(r, m, ri, mi);
        if (nm == -1) return {0, -1};
        r = nr; m = nm;
    }
    return {r, m};
}

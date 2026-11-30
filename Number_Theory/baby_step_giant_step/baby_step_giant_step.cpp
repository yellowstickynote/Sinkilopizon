// Baby-Step Giant-Step
// Solve a^x ≡ b (mod p) for x >= 0
// Returns minimum non-negative x, or -1 if no solution
// bsgs: assumes gcd(a, p) = 1 (a is invertible mod p; p need not be prime)
// ext_bsgs: handles the general case gcd(a, p) > 1

// Requires: modular arithmetic helpers (use __int128 or careful mulmod)
// mulmod to avoid overflow
long long mulmod(long long a, long long b, long long m) {
    return (__int128)a * b % m;
}

long long powmod(long long a, long long b, long long m) {
    long long res = 1; a %= m;
    for (; b > 0; b >>= 1, a = mulmod(a, a, m))
        if (b & 1) res = mulmod(res, a, m);
    return res;
}

// Standard BSGS: gcd(a, p) must be 1
// Solves a^x ≡ b (mod p), returns x >= 0 or -1
long long bsgs(long long a, long long b, long long p) {
    a %= p; b %= p;
    if (b == 1 || p == 1) return 0;
    long long k = (long long)ceil(sqrt((double)p)) + 1;
    // Baby steps: store a^j -> j for j in [0, k)
    unordered_map<long long, long long> table;
    long long cur = b;
    for (long long j = 0; j < k; j++) {
        table[cur] = j;
        cur = mulmod(cur, a, p);
    }
    // Giant steps: find i s.t. a^(i*k) is in table => a^(i*k) = b * a^j => x = i*k - j
    long long ak = powmod(a, k, p);
    cur = 1;
    for (long long i = 1; i <= k + 1; i++) {
        cur = mulmod(cur, ak, p);
        if (table.count(cur)) {
            long long x = i * k - table[cur];
            if (x > 0) return x;
        }
    }
    return -1;
}

// Extended BSGS: handles gcd(a, p) > 1
// Solves a^x ≡ b (mod p), returns minimum x >= 0, or -1
long long ext_bsgs(long long a, long long b, long long p) {
    a %= p; b %= p;
    if (p == 1) return 0;
    if (b == 1) return 0;
    // Peel off factors: bring gcd to 1
    long long g, d = 1, offset = 0;
    // Multiply out gcd factors step by step
    for (;;) {
        g = __gcd(a, p);
        if (g == 1) break;
        if (b % g != 0) return -1;
        b /= g; p /= g;
        d = mulmod(d, a / g, p);
        offset++;
        if (d == b) return offset;
    }
    // Now gcd(a, p) = 1, solve a^x ≡ b * d^{-1} (mod p)
    // d * a^x' ≡ b (mod p) => a^x' ≡ b/d (mod p) with x = x' + offset
    // Compute modular inverse of d
    // Use extended Euclid for d^{-1} mod p
    // Since gcd(a,p)=1 after peeling, we use powmod(d, phi(p)-1, p) or ext_gcd
    // Simple: use __gcd-based inverse via bsgs now
    long long binv = b % p;
    // We need dinv * d ≡ 1 (mod p)
    // Use fermat or ext_gcd; since gcd(d,p) might not be 1 in edge cases,
    // use the general formula: b * modinv(d, p)
    // Compute modinv(d, p) via ext_gcd
    auto modinv = [&](long long v, long long mod) -> long long {
        long long x = 1, y = 0, a0 = v, m0 = mod;
        while (m0) { long long q = a0/m0; a0 -= q*m0; swap(a0,m0); x -= q*y; swap(x,y); }
        return (x % mod + mod) % mod;
    };
    binv = mulmod(binv, modinv(d, p), p);
    long long res = bsgs(a, binv, p);
    return res == -1 ? -1 : res + offset;
}

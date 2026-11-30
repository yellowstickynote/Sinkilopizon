// Lucas' Theorem and Combinatorics
// lucas(n, k, p): C(n, k) mod p using Lucas' theorem (p must be prime)
// Combinatorics: precomputed factorials for C(n,k) mod MOD (MOD prime, n <= MAXN)

// C(n, k) mod p for small p (p prime) using Lucas' theorem
// Works for large n, small prime p
long long lucas(long long n, long long k, long long p) {
    if (k == 0) return 1;
    // C(n, k) mod p = C(n%p, k%p) * C(n/p, k/p) mod p
    // Base C(a, b) for a, b < p
    auto c_small = [&](long long a, long long b) -> long long {
        if (b > a) return 0;
        // Compute C(a, b) mod p directly (a, b < p, so O(b))
        long long num = 1, den = 1;
        b = min(b, a - b);
        for (long long i = 0; i < b; i++) {
            num = num * ((a - i) % p) % p;
            den = den * ((i + 1) % p) % p;
        }
        // Modular inverse of den via Fermat (p is prime)
        auto powmod = [&](long long base, long long exp, long long mod) {
            long long res = 1; base %= mod;
            for (; exp > 0; exp >>= 1, base = base * base % mod)
                if (exp & 1) res = res * base % mod;
            return res;
        };
        return num % p * powmod(den, p - 2, p) % p;
    };
    return c_small(n % p, k % p) * lucas(n / p, k / p, p) % p;
}

// Precomputed factorials for C(n,k) mod MOD (MOD must be prime, n <= MAXN)
struct Combinatorics {
    long long MOD;
    vector<long long> fact, inv_fact;

    // Modular exponentiation
    long long powmod(long long a, long long b, long long mod) const {
        long long res = 1; a %= mod;
        for (; b > 0; b >>= 1, a = a * a % mod)
            if (b & 1) res = res * a % mod;
        return res;
    }

    Combinatorics(int n = 2000005, long long mod = 1000000007LL) : MOD(mod) {
        fact.resize(n + 1); inv_fact.resize(n + 1);
        fact[0] = 1;
        for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % MOD;
        inv_fact[n] = powmod(fact[n], MOD - 2, MOD);
        for (int i = n - 1; i >= 0; i--) inv_fact[i] = inv_fact[i + 1] * (i + 1) % MOD;
    }

    // Binomial coefficient C(n, k) mod MOD
    long long C(long long n, long long k) const {
        if (k < 0 || k > n) return 0;
        return fact[n] % MOD * inv_fact[k] % MOD * inv_fact[n - k] % MOD;
    }

    // Permutation P(n, k) = n! / (n-k)! mod MOD
    long long P(long long n, long long k) const {
        if (k < 0 || k > n) return 0;
        return fact[n] % MOD * inv_fact[n - k] % MOD;
    }

    // Catalan number C_n = C(2n, n) / (n+1) mod MOD
    long long catalan(int n) const {
        return C(2 * n, n) * powmod(n + 1, MOD - 2, MOD) % MOD;
        // Equivalent: C(2n, n) * inv_fact trick
    }
};

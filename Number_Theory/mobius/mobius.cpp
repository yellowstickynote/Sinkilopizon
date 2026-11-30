// Möbius Function and Euler's Totient Sieve
// mobius_sieve(N): computes mu[i] for all i in [0, N]
// phi_sieve(N): computes Euler's totient phi[i] for all i in [0, N]
// count_coprime_pairs(N, M, mu): counts pairs (a,b) with 1<=a<=N, 1<=b<=M, gcd(a,b)=1

// Compute Möbius function for all n in [0, N]
// mu[n] = 0  if n has a squared prime factor
//       = 1  if n is 1 or product of even number of distinct primes
//       = -1 if n is product of odd number of distinct primes
vector<int> mobius_sieve(int N) {
    vector<int> mu(N + 1, 1);
    vector<bool> is_composite(N + 1, false);
    vector<int> primes;
    // Linear sieve
    for (int i = 2; i <= N; i++) {
        if (!is_composite[i]) {
            primes.push_back(i);
            mu[i] = -1;
        }
        for (int j = 0; j < (int)primes.size() && (long long)i * primes[j] <= N; j++) {
            int ip = i * primes[j];
            is_composite[ip] = true;
            if (i % primes[j] == 0) {
                mu[ip] = 0; // p^2 divides ip
                break;
            } else {
                mu[ip] = -mu[i];
            }
        }
    }
    mu[0] = 0; // undefined / 0 by convention
    return mu;
}

// Compute Euler's totient function for all n in [0, N]
// phi[n] = count of integers in [1, n] coprime to n
vector<int> phi_sieve(int N) {
    vector<int> phi(N + 1);
    iota(phi.begin(), phi.end(), 0);
    for (int i = 2; i <= N; i++) {
        if (phi[i] == i) { // i is prime
            for (int j = i; j <= N; j += i)
                phi[j] -= phi[j] / i;
        }
    }
    return phi;
}

// Count pairs (a, b) with 1 <= a <= N, 1 <= b <= M, gcd(a, b) = 1
// Uses Möbius inversion: sum_{d=1}^{min(N,M)} mu[d] * floor(N/d) * floor(M/d)
// mu must be precomputed for [0, min(N,M)]
long long count_coprime_pairs(int N, int M, const vector<int>& mu) {
    long long res = 0;
    int lim = min(N, M);
    for (int d = 1; d <= lim; d++) {
        if (mu[d] != 0)
            res += (long long)mu[d] * (N / d) * (M / d);
    }
    return res;
}

// Count pairs (a, b) with 1 <= a <= N, 1 <= b <= M, gcd(a, b) = g
// Equivalent to count_coprime_pairs(N/g, M/g, mu)
long long count_pairs_gcd(int N, int M, int g, const vector<int>& mu) {
    return count_coprime_pairs(N / g, M / g, mu);
}

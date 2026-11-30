// XOR Linear Basis (Linear Basis over GF(2))
// Maintains a basis for a set of integers under XOR
// Supports: insert, max XOR, min XOR, k-th XOR value, membership, merge

struct XorBasis {
    static constexpr int BITS = 60; // maximum bit width (adjust as needed)
    long long basis[BITS];
    int sz;
    bool has_zero; // true if 0 is representable (i.e., some subset XORs to 0)

    XorBasis() : sz(0), has_zero(false) {
        fill(basis, basis + BITS, 0LL);
    }

    // Insert x into the basis
    // Returns true if x is linearly independent of current basis
    bool insert(long long x) {
        for (int i = BITS - 1; i >= 0; i--) {
            if (!((x >> i) & 1)) continue;
            if (!basis[i]) { basis[i] = x; sz++; return true; }
            x ^= basis[i];
        }
        has_zero = true;
        return false; // x is dependent
    }

    // Maximum XOR achievable as XOR of some subset of inserted elements
    long long max_xor() const {
        long long res = 0;
        for (int i = BITS - 1; i >= 0; i--)
            res = max(res, res ^ basis[i]);
        return res;
    }

    // Minimum non-zero XOR achievable (0 if has_zero)
    long long min_xor() const {
        if (has_zero) return 0;
        for (int i = 0; i < BITS; i++)
            if (basis[i]) return basis[i];
        return 0;
    }

    // Check if x can be represented as XOR of some subset
    bool can_represent(long long x) const {
        for (int i = BITS - 1; i >= 0; i--) {
            if (!((x >> i) & 1)) continue;
            if (!basis[i]) return false;
            x ^= basis[i];
        }
        return true;
    }

    // K-th smallest XOR value (0-indexed)
    // If has_zero, 0 is counted as the 0-th value
    // Returns -1 if k is out of range
    long long kth(long long k) const {
        if (k < 0) return -1;
        long long b[BITS];
        for (int i = 0; i < BITS; i++) b[i] = basis[i];
        // Eliminate lower pivot bits from higher basis rows
        for (int i = 0; i < BITS; i++) {
            if (!b[i]) continue;
            for (int j = i + 1; j < BITS; j++)
                if ((b[j] >> i) & 1) b[j] ^= b[i];
        }
        long long red[BITS];
        int cnt = 0;
        for (int i = 0; i < BITS; i++)
            if (b[i]) red[cnt++] = b[i];
        long long total = (cnt >= 63) ? LLONG_MAX : (1LL << cnt);
        if (!has_zero) k++; // skip 0 since it's not representable
        if (k >= total) return -1;
        long long res = 0;
        for (int i = 0; i < cnt; i++)
            if ((k >> i) & 1) res ^= red[i];
        return res;
    }

    // Merge another basis into this one
    XorBasis merge(const XorBasis& other) const {
        XorBasis res = *this;
        for (int i = BITS - 1; i >= 0; i--)
            if (other.basis[i]) res.insert(other.basis[i]);
        if (other.has_zero) res.has_zero = true;
        return res;
    }
};

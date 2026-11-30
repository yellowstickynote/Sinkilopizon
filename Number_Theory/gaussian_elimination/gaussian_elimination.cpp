// Gaussian Elimination
// Over reals: solves Ax = b with augmented matrix [A|b] (n x n+1)
// Over GF(2): solves XOR linear system using bitmasks

#include <bits/stdc++.h>
using namespace std;

const double EPS = 1e-9;

// Gaussian elimination over reals (floating point)
// a is n x (n+1) augmented matrix [A|b]
// Returns vector of solutions, or empty if no unique solution
vector<double> gauss(vector<vector<double>> a) {
    int n = (int)a.size();
    vector<int> pivot_col(n, -1);
    int col = 0;
    for (int row = 0; row < n && col < n; row++, col++) {
        // Find pivot
        int sel = -1;
        for (int i = row; i < n; i++)
            if (abs(a[i][col]) > EPS && (sel == -1 || abs(a[i][col]) > abs(a[sel][col])))
                sel = i;
        if (sel == -1) { row--; continue; } // no pivot in this column
        swap(a[row], a[sel]);
        pivot_col[row] = col;
        double inv = 1.0 / a[row][col];
        for (int j = col; j <= n; j++) a[row][j] *= inv;
        for (int i = 0; i < n; i++) {
            if (i == row) continue;
            double c = a[i][col];
            for (int j = col; j <= n; j++) a[i][j] -= c * a[row][j];
        }
    }
    // Check consistency and extract solution
    vector<double> sol(n, 0.0);
    for (int row = 0; row < n; row++) {
        if (pivot_col[row] == -1) {
            // Check if this is an inconsistent row
            if (abs(a[row][n]) > EPS) return {}; // no solution
            // Else: free variable => infinitely many solutions, return empty
            return {};
        }
        sol[pivot_col[row]] = a[row][n];
    }
    return sol;
}

// Gaussian elimination over GF(2) (XOR linear algebra)
// Variables are bits; equations are bitmasks where bit i = coefficient of x_i
// Bit n (1LL << n) encodes the RHS constant
struct GaussGF2 {
    int n;                   // number of variables
    vector<long long> basis; // row echelon basis

    GaussGF2(int n) : n(n), basis(n, 0LL) {}

    // Insert equation (bitmask of variables + RHS at bit n)
    // Returns true if the equation is linearly independent
    bool add(long long mask) {
        for (int i = n - 1; i >= 0; i--) {
            if (!((mask >> i) & 1)) continue;
            if (!basis[i]) { basis[i] = mask; return true; }
            mask ^= basis[i];
        }
        return false; // linearly dependent (or zero)
    }

    int rank() const {
        int r = 0;
        for (int i = 0; i < n; i++) if (basis[i]) r++;
        return r;
    }

    // Solve a system of XOR equations
    // eqs: each equation is a bitmask (bit i = coeff of x_i, bit n = RHS)
    // On success, assignment[i] = value of x_i (0 or 1), returns true
    // Returns false if inconsistent; free variables are set to 0
    bool solve(const vector<long long>& eqs, vector<int>& assignment) {
        GaussGF2 g(n);
        for (auto eq : eqs) {
            long long rem = eq;
            for (int i = n - 1; i >= 0; i--) {
                if (!((rem >> i) & 1)) continue;
                if (!g.basis[i]) { g.basis[i] = rem; rem = 0; break; }
                rem ^= g.basis[i];
            }
            if ((rem >> n) & 1) return false;
        }
        // Back-substitute (basis[i] has pivot bit i and only lower bits 0..i-1)
        assignment.assign(n, 0);
        for (int i = 0; i < n; i++) {
            if (!g.basis[i]) continue;
            long long row = g.basis[i];
            int val = (row >> n) & 1;
            for (int j = 0; j < i; j++)
                if ((row >> j) & 1) val ^= assignment[j];
            assignment[i] = val;
        }
        return true;
    }
};

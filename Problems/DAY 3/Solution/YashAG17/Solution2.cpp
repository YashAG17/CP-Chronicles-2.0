#include <bits/stdc++.h>
using namespace std;
// Approach: Meet in the middle. Split array into two halves, generate all
// subset sums mod m for each half. Sort the second half's sums.
// For each sum x of the first half, binary search the largest b with x + b < m
// (gives x + b), and also try the largest b overall ((x + b) % m). Take the max.
// Time Complexity: O(2^(n/2) * n)   Space Complexity: O(2^(n/2))
typedef long long ll;
ll m;

vector<ll> allSums(const vector<ll>& v) {
    int k = v.size();
    vector<ll> s(1 << k);
    for (int mask = 0; mask < (1 << k); mask++) {
        ll t = 0;
        for (int j = 0; j < k; j++) if (mask >> j & 1) t += v[j];
        s[mask] = t % m;
    }
    return s;
}

int main() {
    int n; cin >> n >> m;
    vector<ll> a(n);
    for (auto& x : a) { cin >> x; x %= m; }
    vector<ll> L(a.begin(), a.begin() + n / 2), R(a.begin() + n / 2, a.end());
    vector<ll> A = allSums(L), B = allSums(R);
    sort(B.begin(), B.end());
    ll best = 0;
    for (ll x : A) {
        auto it = lower_bound(B.begin(), B.end(), m - x);   // first b with x+b >= m
        if (it != B.begin()) best = max(best, x + *prev(it)); // largest b with x+b < m
        best = max(best, (x + B.back()) % m);
    }
    cout << best << "\n";
}
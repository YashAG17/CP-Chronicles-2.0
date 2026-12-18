#include <bits/stdc++.h>
using namespace std;

// Approach: Meet in the middle. Split the array into two halves,
// generate all subset sums of each half (2^20 each).
// Sort the second half's sums; for every sum s of the first half,
// count sums equal to x - s using binary search (equal_range).
// Time Complexity: O(2^(n/2) * n)   Space Complexity: O(2^(n/2))

typedef long long ll;

vector<ll> allSums(const vector<ll>& v) {
    int m = v.size();
    vector<ll> sums(1 << m);
    for (int mask = 0; mask < (1 << m); mask++) {
        ll s = 0;
        for (int j = 0; j < m; j++) if (mask >> j & 1) s += v[j];
        sums[mask] = s;
    }
    return sums;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; ll x; cin >> n >> x;
    vector<ll> a(n);
    for (auto& v : a) cin >> v;
    vector<ll> L(a.begin(), a.begin() + n / 2), R(a.begin() + n / 2, a.end());
    vector<ll> A = allSums(L), B = allSums(R);
    sort(B.begin(), B.end());
    ll ans = 0;
    for (ll s : A) {
        auto r = equal_range(B.begin(), B.end(), x - s);
        ans += r.second - r.first;
    }
    cout << ans << "\n";
}
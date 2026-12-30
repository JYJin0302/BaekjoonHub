// Problem: CF 1930E — 2..3...4.... Wonderful! Wonderful!
// Platform: Codeforces
// URL: https://codeforces.com/problemset/problem/1930/E
// Date: 2026-12-30

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define x first
#define y second
#define all(x) x.begin(), x.end()
#define mp make_pair

const int mod = 998244353;

ll F[1000101];
ll invF[1000101];
ll nCr(int n, int r) {
  ll ret = F[n] * invF[r] % mod;
  ret = ret * invF[n - r] % mod;
  return ret;
}
ll fastPow(ll b, ll ex) {
  ll ret = 1;
  while (ex) {
    if (ex & 1) ret = ret * b % mod;
    b = b * b % mod;
    ex >>= 1;
  }
  return ret;
}

void solve() {
  int n;
  cin >> n;

  for (int k = 1; k * 2 < n; k++) {
    ll ret = 1;
    for (int b = 2 * k; b < n; b += 2 * k) {
      ret += nCr(n, b) - nCr(n - b + 2 * k - 1, 2 * k - 1);
    }
    ret = (ret % mod + mod) % mod;
    cout << ret << ' ';
  }
  cout << '\n';
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(0);

  int maxN = 1000000;
  F[0] = 1;
  for (int i = 1; i <= maxN + 1; i++) {
    F[i] = F[i - 1] * i % mod;
  }
  invF[maxN + 1] = fastPow(F[maxN + 1], mod - 2);
  for (int i = maxN; i >= 0; i--) {
    invF[i] = invF[i + 1] * (i + 1) % mod;
  }

  int t = 1;
  cin >> t;
  while (t--) {
    solve();
  }
  return 0;
}

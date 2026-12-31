// Problem: 35223 - 숨겨진 순열
// Platform: BOJ
// URL: https://www.acmicpc.net/problem/35223
// Date: 2026-12-31

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define x first
#define y second
#define all(x) x.begin(), x.end()
#define mp make_pair

#define NO                      \
	{                           \
		cout << "impossible\n"; \
		return;                 \
	}

const int mod = 998244353;
ll getInput() {
	string s;
	cin >> s;
	ll val = 0;
	for (auto f : s) {
		val = val * 10 + f - '0';
		val %= mod;
	}
	return val;
}

int phi[101];
ll pw2[101];

void solve() {
	int n, k;
	cin >> n >> k;

	vector<int> P(k);
	for (auto& i : P) cin >> i;

	vector<int> pos(n + 1, -1);
	for (int i = 0; i < k; i++) {
		if (P[i] <= n) pos[P[i]] = i;
	}

	vector<ll> M(k);
	for (auto& i : M) { i = getInput(); }

	phi[1] = 1;
	for (int i = 2; i <= n; i++) {
		for (int j = 1; j < i; j++) {
			if (gcd(j, i) == 1) phi[i]++;
		}
	}

	pw2[0] = 1;
	for (int i = 1; i <= n; i++) { pw2[i] = pw2[i - 1] * 2 % mod; }

	vector<int> E(k);

	for (int i = k - 1; i >= 0; i--) {
		for (int j = 0; j < i; j++) {
			if (P[i] % P[j] == 0) M[i] += M[j];
		}
		M[i] %= mod;
		int ret = 0;
		while (ret <= n && pw2[ret] != M[i]) ret++;
		if (ret > n) NO;
		E[i] = ret;
	}

	vector<ll> res(n + 1);
	for (int i = 1; i <= n; i++) {
		if (pos[i] == -1) continue;
		ll val = E[pos[i]];
		for (int j = 1; j < i; j++) {
			if (i % j == 0 && pos[j] != -1) { val -= res[j] * phi[j]; }
		}
		// cout << i << " | " << val << ' ' << phi[i] << '\n';
		if (val % phi[i] != 0) NO;
		res[i] = val / phi[i];
	}

	// for (auto f : res) cout << f << ' ';
	// cout << '\n';

	for (int i = n; i >= 1; i--) {
		for (int j = i * 2; j <= n; j += i) { res[i] -= res[j]; }
	}

	// checksum
	ll sum = 0;
	for (int i = 1; i <= n; i++) {
		sum += res[i] * i;
		if (res[i] < 0) NO;
	}
	if (sum != n) NO;

	// check input
	ll mx = 1;
	for (int i = 1; i <= n; i++) {
		if (res[i]) {
			mx = mx * i / gcd(mx, i);
			if (mx > P.back()) NO;
		}
	}
	if (mx != P.back()) NO;
	for (int i = 0; i < k; i++) {
		if (mx % P[i] != 0) NO;
	}

	{
		int li = 0, ri = k - 1;
		ll cur = 1;
		while (cur * cur <= mx) {
			if (mx % cur != 0) {
				cur++;
				continue;
			}
			if (P[li] != cur || P[ri] != mx / cur) NO;
			li++, ri--;
			cur++;
		}
	}

	{
		for (int i = 0; i < k; i++) {
			int cnt = 0;
			for (int j = 1; j <= n; j++) { cnt += res[j] * gcd(j, P[i]); }
			if (cnt != E[i]) NO;
		}
	}

	// ok
	vector<int> ans;
	ans.reserve(n);
	int cur = 0;
	for (int i = 1; i <= n; i++) {
		while (res[i]--) {
			ans.push_back(cur + i);
			for (int j = 1; j < i; j++) ans.push_back(cur + j);
			cur += i;
		}
	}

	for (auto f : ans) cout << f << ' ';
	cout << '\n';
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);

	int t = 1;
	// cin >> t;
	while (t--) { solve(); }
	return 0;
}

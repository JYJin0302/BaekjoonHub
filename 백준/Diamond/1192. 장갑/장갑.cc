// Problem: 1192 - Gloves
// Platform: BOJ
// URL: https://www.acmicpc.net/problem/1192
// Date: 2027-01-02

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define x first
#define y second
#define all(x) x.begin(), x.end()
#define mp make_pair

ll L[20], R[20];
ll cntL[1 << 20], cntR[1 << 20];
ll minL[1 << 20], minR[1 << 20];

void solve() {
	int n;
	cin >> n;

	for (int i = 0; i < n; i++) cin >> L[i];
	for (int i = 0; i < n; i++) cin >> R[i];

	memset(minL, -1, sizeof minL);
	memset(minR, -1, sizeof minR);

	for (int s = 0; s < (1 << n); s++) {
		for (int i = 0; i < n; i++) {
			if (s & (1 << i)) {
				cntL[s] += L[i];
				cntR[s] += R[i];
				if (minL[s] == -1 || minL[s] > L[i]) minL[s] = L[i];
				if (minR[s] == -1 || minR[s] > R[i]) minR[s] = R[i];
			}
		}
	}

	ll totL = cntL[(1 << n) - 1];
	ll totR = cntR[(1 << n) - 1];

	vector<pair<ll, ll>> tmp;
	for (int s = 0; s < (1 << n); s++) {
		pair<ll, ll> p = mp(cntL[s], totR - cntR[s]);
		tmp.push_back(p);
	}
	sort(all(tmp));

	vector<pair<ll, ll>> stk;
	stk.reserve(1 << n);
	for (auto [a, b] : tmp) {
		while (!stk.empty() && stk.back().y <= b) stk.pop_back();
		stk.push_back(mp(a, b));
	}

	// for (auto [a, b] : stk) cout << a << ' ' << b << " | ";
	// cout << '\n';

	pair<ll, ll> ans = mp(totL, totR);

	for (int i = 1; i < (int)stk.size(); i++) {
		ll a = stk[i - 1].x + 1, b = stk[i].y + 1;
		if (a + b < ans.x + ans.y) ans = mp(a, b);
	}

	cout << ans.x << '\n' << ans.y << '\n';
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);

	int t = 1;
	// cin >> t;
	while (t--) { solve(); }
	return 0;
}

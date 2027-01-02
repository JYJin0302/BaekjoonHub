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

void solve() {
	int n;
	cin >> n;

	for (int i = 0; i < n; i++) cin >> L[i];
	for (int i = 0; i < n; i++) cin >> R[i];

	ll totL = 0, totR = 0;
	for (int i = 0; i < n; i++) totL += L[i], totR += R[i];

	vector<pair<ll, ll>> stk, ret;
	stk.reserve(1 << n);
	ret.reserve(1 << n);

	stk.push_back(mp(0, totR));
	for (int i = 0; i < n; i++) {
		ret.clear();

		int i1 = 0, i2 = 0;
		int sn = (int)stk.size();
		while (i1 < sn && i2 < sn) {
			pair<ll, ll> p1 = stk[i1];
			pair<ll, ll> p2 = stk[i2];
			p2.x += L[i], p2.y -= R[i];

			if (p1 <= p2) {
				while (!ret.empty() && ret.back().y <= p1.y) ret.pop_back();
				ret.push_back(p1);
				i1++;
			} else {
				while (!ret.empty() && ret.back().y <= p2.y) ret.pop_back();
				ret.push_back(p2);
				i2++;
			}
		}

		while (i1 < sn) {
			pair<ll, ll> p1 = stk[i1++];
			while (!ret.empty() && ret.back().y <= p1.y) ret.pop_back();
			ret.push_back(p1);
		}
		while (i2 < sn) {
			pair<ll, ll> p2 = stk[i2++];
			p2.x += L[i], p2.y -= R[i];
			while (!ret.empty() && ret.back().y <= p2.y) ret.pop_back();
			ret.push_back(p2);
		}

		swap(stk, ret);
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

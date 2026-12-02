#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ld = long double;

#define all(x) begin(x), end(x)
#define x first
#define y second
#define mp make_pair

void solve() {
	int n;
	cin >> n;
	vector<ll> P(n);
	for (auto& i : P) cin >> i;

	int sn = (1 << n);

	vector<string> G(sn);
	for (auto& i : G) cin >> i;

	vector<pair<int, int>> O;
	for (int i = 0; i < sn; i++) {
		int cnt = 0;
		for (auto f : G[i])
			if (f == '#') cnt++;
		O.push_back(mp(cnt, i));
	}
	sort(all(O));

	vector<ll> ans1(sn, 1), ans2(sn, 1);
	for (int i = 1; i <= n; i++) {
		int r = O[i].y;
		for (int j = 0; j < sn; j++) {
			if (G[r][j] == '#') ans2[j] *= P[i - 1];
		}
	}

	for (int i = 0; i < sn; i++) {
		ll tar = 0;
		for (auto f : P)
			if (f == ans2[i]) tar = f;
		if (!tar) continue;
		for (int j = 0; j < sn; j++) {
			if (G[j][i] == '#') ans1[j] *= tar;
		}
	}

	// final check
	for (int i = 0; i < sn; i++) {
		for (int j = 0; j < sn; j++) {
			ll ret = gcd(ans1[i], ans2[j]);
			if ((ret == 1) != (G[i][j] == '.')) {
				cout << "No\n";
				return;
			}
		}
	}

	vector<ll> perm(sn, 1);
	for (int i = 0; i < sn; i++) {
		for (int j = 0; j < n; j++) {
			if (i & (1 << j)) perm[i] *= P[j];
		}
	}
	sort(all(perm));

	vector<ll> tmp = ans1;
	sort(all(tmp));
	for (int j = 0; j < sn; j++) {
		if (tmp[j] != perm[j]) {
			cout << "No\n";
			return;
		}
	}
	tmp = ans2;
	sort(all(tmp));
	for (int j = 0; j < sn; j++) {
		if (tmp[j] != perm[j]) {
			cout << "No\n";
			return;
		}
	}

	cout << "Yes\n";
	for (auto f : ans1) cout << f << ' ';
	cout << '\n';
	for (auto f : ans2) cout << f << ' ';
	cout << '\n';
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);

	int t = 1;
	// cin >> t;
	for (int i = 0; i < t; i++) { solve(); }
	return 0;
}
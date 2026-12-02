#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ld = long double;

#define all(x) begin(x), end(x)
#define x first
#define y second
#define mp make_pair

int Elst[1010][1010];
int sz[1010];

int root[1010];
int find(int n) {
	if (root[n] == n) return n;
	return root[n] = find(root[n]);
}

void solve() {
	int n, m;
	cin >> n >> m;

	vector<pair<int, int>> E;
	for (int i = 0; i < m; i++) {
		int a, b;
		cin >> a >> b;
		if (a > b) swap(a, b);
		E.push_back(mp(a, b));
		Elst[a][b] = i + 1;
	}

	for (int i = 1; i <= n; i++) {
		sz[i] = 1;
		root[i] = i;
	}

	int nd = 0;
	int cur = 0;
	for (int i = 1; i <= n; i++) {
		for (int j = i + 1; j <= n; j++) {
			if (Elst[i][j] == 0) {
				int ti = find(i);
				int tj = find(j);
				if (ti != tj) {
					nd -= sz[ti] * (sz[ti] - 1) / 2;
					nd -= sz[tj] * (sz[tj] - 1) / 2;
					root[tj] = ti;
					sz[ti] += sz[tj];
					nd += sz[ti] * (sz[ti] - 1) / 2;
				}
				cur++;
			}
		}
	}

	vector<int> ans(m);
	for (int i = m - 1; i >= 0; i--) {
		// cout << i << " | " << cur << ' ' << nd << '\n';
		if (cur != nd) ans[i] = -1;
		else { ans[i] = 1; }

		auto [a, b] = E[i];

		int ti = find(a);
		int tj = find(b);
		if (ti != tj) {
			nd -= sz[ti] * (sz[ti] - 1) / 2;
			nd -= sz[tj] * (sz[tj] - 1) / 2;
			root[tj] = ti;
			sz[ti] += sz[tj];
			nd += sz[ti] * (sz[ti] - 1) / 2;
		}
		cur++;
	}

	for (auto f : ans) {
		if (f == 1) cout << "Yes\n";
		else cout << "No\n";
	}
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);

	int t = 1;
	// cin >> t;
	for (int i = 0; i < t; i++) { solve(); }
	return 0;
}
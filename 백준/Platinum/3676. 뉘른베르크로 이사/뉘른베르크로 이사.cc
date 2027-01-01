// Problem: 3676 - Moving to Nuremberg
// Platform: BOJ
// URL: https://www.acmicpc.net/problem/3676
// Date: 2027-01-01

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define x first
#define y second
#define all(x) x.begin(), x.end()
#define mp make_pair

vector<pair<int, int>> adj[50505];
ll M[50505];

pair<ll, ll> dp[50505];
ll ans[50505];

void dfs(int v, int pv = -1) {
	dp[v] = mp(0, M[v]);
	for (auto [f, t] : adj[v])
		if (f != pv) {
			dfs(f, v);
			dp[v].x += dp[f].x + t * dp[f].y;
			dp[v].y += dp[f].y;
		}
}

void dfs2(int v, int pv = -1, pair<ll, ll> dpU = {0, 0}) {
	ans[v] = dpU.x + dp[v].x;
	pair<ll, ll> cur = mp(ans[v], dpU.y + dp[v].y);
	for (auto [f, t] : adj[v])
		if (f != pv) {
			cur.x -= dp[f].x + t * dp[f].y;
			cur.y -= dp[f].y;

			dfs2(f, v, mp(cur.x + t * cur.y, cur.y));

			cur.x += dp[f].x + t * dp[f].y;
			cur.y += dp[f].y;
		}
}

void solve() {
	int n;
	cin >> n;

	for (int i = 1; i <= n; i++) {
		adj[i].clear();
		M[i] = 0;
	}

	for (int i = 0; i < n - 1; i++) {
		int a, b, t;
		cin >> a >> b >> t;
		adj[a].push_back(mp(b, t));
		adj[b].push_back(mp(a, t));
	}

	int m;
	cin >> m;
	while (m--) {
		int a, b;
		cin >> a >> b;
		M[a] += b;
	}

	dfs(1);
	dfs2(1);

	vector<int> ret;
	ret.reserve(n);
	for (int i = 1; i <= n; i++) {
		if (ret.empty() || ans[ret.back()] > ans[i]) {
			ret.clear();
			ret.push_back(i);
		} else if (ans[ret.back()] == ans[i]) ret.push_back(i);
	}

	cout << 2 * ans[ret.back()] << '\n';
	for (auto f : ret) cout << f << ' ';
	cout << '\n';
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);

	int t = 1;
	cin >> t;
	while (t--) { solve(); }
	return 0;
}

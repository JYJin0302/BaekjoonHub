// Problem: 3979 - Last Minute Constructions
// Platform: BOJ
// URL: https://www.acmicpc.net/problem/3979
// Date: 2027-01-02

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define x first
#define y second
#define all(x) x.begin(), x.end()
#define mp make_pair

vector<pair<int, int>> edge;
int inD[101010];
int outD[101010];
int nxt[101010];
vector<int> adj[101010];

int dp[101010];
bool done[101010];
bool err = 0;

int eCnt;
void dfs(int v, int pv = -1) {
	done[v] = 1;
	vector<int> tmp;
	if (dp[v]) tmp.push_back(dp[v]);
	dp[v] = 0;
	for (auto f : adj[v])
		if (f != pv) {
			dfs(f, v);
			if (dp[f]) { tmp.push_back(dp[f]); }
		}

	int tn = (int)tmp.size();
	if (tn >= 3) err = 1;
	else if (tn == 2) {
		if ((tmp[0] > 0) == (tmp[1] > 0)) err = 1;
		int u = tmp[0], v = tmp[1];
		if (u < v) swap(u, v);
		eCnt++;
		nxt[abs(v)] = abs(u);
	} else if (tn == 1) {
		dp[v] = tmp[0];
	}
}

void solve() {
	int n, m, t;
	cin >> n >> m >> t;

	int S, E;
	cin >> S >> E;
	S++, E++;

	for (int i = 1; i <= n; i++) {
		adj[i].clear();
		inD[i] = outD[i] = 0;
		dp[i] = 0;
		done[i] = 0;
		nxt[i] = -1;
	}

	edge.clear();
	while (m--) {
		int a, b;
		cin >> a >> b;
		a++, b++;
		edge.push_back(mp(a, b));
	}

	eCnt = t + 1;
	while (t--) {
		int a, b;
		cin >> a >> b;
		a++, b++;
		inD[b]++;
		outD[a]++;
		nxt[a] = b;
	}

	inD[S]++;
	outD[E]++;
	nxt[E] = S;

	vector<bool> used(n + 1);
	for (int i = 1; i <= n; i++) {
		if (inD[i] > 1 || outD[i] > 1) {
			cout << "IMPOSSIBLE\n";
			return;
		}
		if (inD[i] == 1 && outD[i] == 1) used[i] = 1;
	}

	for (auto [a, b] : edge) {
		if (!used[a] && !used[b]) {
			adj[a].push_back(b);
			adj[b].push_back(a);
		}
	}

	// path finding
	vector<pair<int, int>> path;
	vector<bool> vis(n + 1);
	for (int i = 1; i <= n; i++) {
		if (inD[i] == 0 && nxt[i] != -1) {
			int s = i;
			int t = i;
			while (nxt[t] != -1) { t = nxt[t]; }

			// cout << "path: " << s << ' ' << t << '\n';
            dp[s] = s;
            dp[t] = -t;
		}
	}

	err = 0;
	for (int i = 1; i <= n; i++) {
		if (!done[i]) {
			dfs(i);
			if (dp[i]) err = 1;
		}
	}

	if (err) {
		cout << "IMPOSSIBLE\n";
		return;
	}
	int cx = S;
	while (!vis[cx]) {
		vis[cx] = 1;
		cx = nxt[cx];
		eCnt--;
	}
	if (eCnt == 0) cout << "POSSIBLE\n";
	else cout << "IMPOSSIBLE\n";
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);

	edge.reserve(101010);

	int t = 1;
	cin >> t;
	while (t--) { solve(); }
	return 0;
}

// Problem: 33729 - Bessie's Function
// Platform: BOJ
// URL: https://www.acmicpc.net/problem/33729
// Date: 2027-01-01

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define x first
#define y second
#define all(x) x.begin(), x.end()
#define mp make_pair

int P[202020];
int from[202020];
ll C[202020];
vector<int> rev[202020];

bool vis[202020];
bool inCycle[202020];

vector<int> track, path;
pair<ll, ll> dp[202020];  // dp[v][0] : 선택 안함, 1 :선택함 -> 최대비용

void dfs(int v) {
	vis[v] = 1;
	dp[v].y = C[v];
	for (auto f : rev[v]) {
		if (!inCycle[f]) {
			dfs(f);
			dp[v].x += max(dp[f].x, dp[f].y);
			dp[v].y += dp[f].x;
		}
	}
}

const ll INF = 1e17;
ll go(int x) {
	track.clear();
	while (!vis[x]) {
		vis[x] = 1;
		track.push_back(x);
		x = P[x];
	}

	int root = x;
	path.clear();
	while (!track.empty()) {
		int v = track.back();
		inCycle[v] = 1;
		track.pop_back();
		path.push_back(v);
		if (v == root) break;
	}
	int tn = (int)path.size();
	vector<pair<ll, ll>> A;
	A.reserve(tn);

	for (auto f : path) {
		dfs(f);
		A.push_back(dp[f]);
	}

	if (tn == 1) { return dp[root].x + C[root]; }
	vector<pair<ll, ll>> tdp(tn);
	// 0번 사용
	tdp[0] = mp(-INF, A[0].y);
	for (int i = 1; i < tn; i++) {
		tdp[i].x = A[i].x + max(tdp[i - 1].x, tdp[i - 1].y);
		tdp[i].y = A[i].y + tdp[i - 1].x;
	}

	ll ret = tdp[tn - 1].x;
	tdp = vector<pair<ll, ll>>(tn);

	// 0 번 미사용
	tdp[0] = mp(A[0].x, -INF);
	for (int i = 1; i < tn; i++) {
		tdp[i].x = A[i].x + max(tdp[i - 1].x, tdp[i - 1].y);
		tdp[i].y = A[i].y + tdp[i - 1].x;
	}

	ret = max({ret, tdp[tn - 1].x, tdp[tn - 1].y});
	return ret;
}

void solve() {
	int n;
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> P[i];
		rev[P[i]].push_back(i);
	}
	for (int i = 1; i <= n; i++) cin >> C[i];

	track.reserve(n);
	path.reserve(n);
	ll ans = 0;
	for (int i = 1; i <= n; i++) {
		if (!vis[i]) { ans += go(i); }
	}

	ll tot = 0;
	for (int i = 1; i <= n; i++) tot += C[i];
	cout << tot - ans << '\n';
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);

	int t = 1;
	// cin >> t;
	while (t--) { solve(); }
	return 0;
}

// Problem: 23834 - 커여운 키위
// Platform: BOJ
// URL: https://www.acmicpc.net/problem/23834
// Date: 2027-01-02

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define x first
#define y second
#define all(x) x.begin(), x.end()
#define mp make_pair

void solve() {
	int n, m;
	cin >> n >> m;

	vector<ll> A(n + 1), B(n + 1);
	for (int i = 1; i <= n; i++) cin >> A[i];
	for (int i = 1; i <= n; i++) cin >> B[i];

	vector<ll> sA(n + 1);
	for (int i = 1; i <= n; i++) { sA[i] = sA[i - 1] + A[i]; }

	vector<ll> dp(n + 1);   // dp[i] : i번째에서 왼쪽으로 감
	vector<ll> dp2(n + 1);  // dp2[i] : i 번째에서 오른쪽으로 감 (연속 m-1번 이하)
	priority_queue<pair<ll, ll>> pq;
	pq.push(mp(0, 0));
	ll ans = 0;
	for (int i = 1; i <= n; i++) {
		if (i >= m) { ans = max(ans, sA[i] - sA[i - m] + dp[i - m] + B[i]); }
		while (!pq.empty() && pq.top().y <= i - m) pq.pop();
		dp[i] = max(dp[i - 1], dp2[i - 1]) - A[i];
		if (pq.empty()) dp2[i] = -1e12;
		else dp2[i] = pq.top().x + sA[i];
		pq.push(mp(dp[i] - sA[i], i));
	}
	cout << max({ans, dp[n], dp2[n]}) << '\n';
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);

	int t = 1;
	// cin >> t;
	while (t--) { solve(); }
	return 0;
}

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128;

#define x first
#define y second
#define mp make_pair
#define all(x) x.begin(), x.end()

const ll INF = 2e18;

pair<ll, ll> getIntersection(pair<ll, ll> p1, pair<ll, ll> p2) {
	assert(p1.x != p2.x);
	ll num = p2.y - p1.y;
	ll den = p1.x - p2.x;
	if (den < 0) den *= -1, num *= -1;
	return mp(num, den);
}

void solve() {
	ll X, T;
	ll N, M, W;
	cin >> X >> N >> M >> W >> T;

	vector<ll> S(N + 2);
	for (int i = 1; i <= N; i++) cin >> S[i];
	S[N + 1] = X;
	sort(all(S));
	N++;

	vector<ll> C(M + 1), D(M + 1);
	{
		vector<pair<ll, ll>> P(M + 1);  // people 정보
		P[0] = mp(0, 0);
		for (int i = 1; i <= M; i++) cin >> P[i].x >> P[i].y;
		sort(all(P));

		for (int i = 1; i <= M; i++) {
			D[i] = P[i].x;
			C[i] = P[i].y;
		}
	}

	// total cost
	vector<ll> curCost(M + 1);
	ll totalCost = W;
	{
		ll base = X / T;
		totalCost += base * W;
		ll rem = X % T;
		for (int i = 1; i <= M; i++) {
			curCost[i] = base * W;

			if (rem > D[i]) { curCost[i] += W; }
			totalCost += curCost[i];
		}
	}

	vector<int> pos(M + 1, N + 1);
	for (int i = 1; i <= N; i++) {
		ll T1 = S[i];
		int p = lower_bound(all(D), T1 % T) - D.begin() - 1;
		pos[p] = min(pos[p], i);
	}

	vector<ll> P(M + 1);
	for (int i = 1; i <= M; i++) {
		P[i] = curCost[i] - C[i];
		P[i] += P[i - 1];
	}

	vector<ll> dp(M + 1);
	vector<pair<ll, ll>> stk;
	stk.push_back({0, dp[0] - P[0]});
	for (int i = 1; i <= M; i++) {
		dp[i] = dp[i - 1];

		if (pos[i] != N + 1) {
			// get Val
			ll X = (S[pos[i]] / T) * W;
			int L = 0, R = (int)stk.size() - 1;
			while (L < R) {
				int md = (L + R) >> 1;
				// get intersection
				auto [a, b] = getIntersection(stk[md], stk[md + 1]);
				if (a > (i128)b * X) {
					R = md;
				} else L = md + 1;
			}
			auto [a, b] = stk[L];

			ll val = a * X + b;
			dp[i] = max(dp[i], P[i] - i * X + val);
		}

		// insert
		{
			pair<ll, ll> Z = {i, dp[i] - P[i]};
			while (stk.size() >= 2) {
				auto p2 = stk.back();
				stk.pop_back();
				auto p1 = stk.back();

				// intersection check
				auto [a, b] = getIntersection(p1, p2);
				auto [c, d] = getIntersection(p2, Z);

				if ((i128)a * d < (i128)b * c) {
					stk.push_back(p2);
					break;
				}
			}
			stk.push_back(Z);
		}
	}

	cout << totalCost - dp[M] << '\n';
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);

	int t = 1;
	// cin >> t;
	while (t--) { solve(); }
	return 0;
}
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128;

#define x first
#define y second
#define mp make_pair
#define all(x) x.begin(), x.end()

ll ccw(pair<ll, ll> a, pair<ll, ll> b, pair<ll, ll> c) {
	ll ret = a.x * b.y + b.x * c.y + c.x * a.y;
	ret -= a.y * b.x + b.y * c.x + c.y * a.x;
	return ret;
}

vector<pair<ll, ll>> getHull(const vector<ll>& v) {
	int n = (int)v.size();
	vector<pair<ll, ll>> ret;

	for (int i = 0; i < n; i++) {
		pair<ll, ll> cur = mp(i, v[i]);

		while ((int)ret.size() >= 2) {
			auto p2 = ret.back();
			ret.pop_back();
			auto p1 = ret.back();
			if (ccw(p1, p2, cur) <= 0) {
			} else {
				ret.push_back(p2);
				break;
			}
		}
		ret.push_back(cur);
	}
	return ret;
}

void solve() {
	int n, m;
	cin >> n >> m;

	n++, m++;
	vector<ll> R(n), C(m);

	for (auto& i : R) cin >> i;

	for (auto& i : C) cin >> i;

	vector<pair<ll, ll>> R_hull = getHull(R);
	vector<pair<ll, ll>> C_hull = getHull(C);

	vector<bool> usedR(n), usedC(m);
	for (auto [a, b] : R_hull) usedR[a] = 1;
	for (auto [a, b] : C_hull) usedC[a] = 1;

	int ixR = 0, ixC = 0;
	ll ans = 0;
	int cx = 0, cy = 0;

	while (1) {
		if (cx == n - 1 && cy == m - 1) break;

		while (ixR < (int)R_hull.size() && R_hull[ixR].x < cx) ixR++;

		while (ixC < (int)C_hull.size() && C_hull[ixC].x < cy) ixC++;

		if (cx == n - 1 || !usedC[cy]) {
			ans += R[cx];
			cy++;
		} else if (cy == m - 1 || !usedR[cx]) {
			ans += C[cy];
			cx++;
		} else {
			ll n1, n2, d1, d2;
			d1 = R_hull[ixR + 1].x - R_hull[ixR].x;
			n1 = R_hull[ixR + 1].y - R_hull[ixR].y;
			d2 = C_hull[ixC + 1].x - C_hull[ixC].x;
			n2 = C_hull[ixC + 1].y - C_hull[ixC].y;

			if (n1 * d2 < n2 * d1) {
				ans += C[cy];
				cx++;
			} else {
				ans += R[cx];
				cy++;
			}
		}
	}

	cout << ans << '\n';
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);

	int t = 1;
	//cin >> t;
	while (t--) { solve(); }
	return 0;
}
// Problem: 21182 - 이상한 얼룩이지만 괜찮아
// Platform: BOJ
// URL: https://www.acmicpc.net/problem/21182
// Date: 2027-01-01

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define x first
#define y second
#define all(x) x.begin(), x.end()
#define mp make_pair

ll dist2(pair<ll, ll> v1, pair<ll, ll> v2) { return (v1.x - v2.x) * (v1.x - v2.x) + (v1.y - v2.y) * (v1.y - v2.y); }

int n;
ll getAns(vector<pair<ll, ll>>& V) {
	ll minX, maxX, minY, maxY;
	minX = maxX = V[0].x;
	minY = maxY = V[0].y;
	for (int i = 0; i < n; i++) {
		minX = min(minX, V[i].x);
		maxX = max(maxX, V[i].x);
		minY = min(minY, V[i].y);
		maxY = max(maxY, V[i].y);
	}

	auto calc = [&](ll x, ll y) {
		ll ret = 0;
		for (int i = 0; i < n; i++) { ret = max(ret, dist2(V[i], mp(x, y))); }
		return ret;
	};

	auto f = [&](ll x) {
		ll yL = minY, yR = maxY;
		ll ret = LLONG_MAX;
		while (yR > yL + 2) {
			ll y1 = (2 * yL + yR) / 3;
			ll y2 = (yL + 2 * yR) / 3;

			ll val1 = calc(x, y1);
			ll val2 = calc(x, y2);
			if (val1 <= val2) {
				yR = y2;
				ret = val1;
			} else {
				yL = y1;
				ret = val2;
			}
		}
		for (ll y = yL; y <= yR; y++) ret = min(ret, calc(x, y));
		return ret;
	};

	ll ret = LLONG_MAX;
	while (maxX > minX + 2) {
		ll x1 = (2 * minX + maxX) / 3;
		ll x2 = (2 * maxX + minX) / 3;

		ll val1 = f(x1);
		ll val2 = f(x2);
		if (val1 <= val2) {
			maxX = x2;
			ret = val1;
		} else {
			minX = x1;
			ret = val2;
		}
	}
	for (ll x = minX; x <= maxX; x++) { ret = min(ret, f(x)); }
	return ret;
}

ll getInput() {
	string s;
	cin >> s;

	int cnt = 0;
	bool isD = 0;
	bool isNeg = 0;
	ll val = 0;
	for (auto f : s) {
		if (f == '-') {
			isNeg = 1;
			continue;
		}
		if (f == '.') {
			isD = 1;
			continue;
		}
		if (isD) cnt++;
		val = val * 10 + (f - '0');
	}
	while (cnt < 6) val = val * 10, cnt++;
	if (isNeg) val *= -1;
	return val;
}

void solve() {
	cin >> n;

	vector<array<ll, 3>> A(n);
	for (auto& i : A) {
		for (int j = 0; j < 3; j++) { i[j] = getInput(); }
	}
	vector<pair<ll, ll>> V(n);
	vector<ll> ans;
	// XY
	for (int i = 0; i < n; i++) { V[i] = mp(A[i][0], A[i][1]); }
	ans.push_back(getAns(V));
	// YZ
	for (int i = 0; i < n; i++) { V[i] = mp(A[i][2], A[i][1]); }
	ans.push_back(getAns(V));
	// XZ
	for (int i = 0; i < n; i++) { V[i] = mp(A[i][2], A[i][0]); }
	ans.push_back(getAns(V));
	cout << fixed << setprecision(15);
	cout << 2 * (sqrtl(*min_element(all(ans)))) / 1000000 << '\n';
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);

	int t = 1;
	// cin >> t;
	while (t--) { solve(); }
	return 0;
}

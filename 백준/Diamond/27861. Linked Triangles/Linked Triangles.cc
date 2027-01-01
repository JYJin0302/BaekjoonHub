// Problem: 27861 - G∙연결된 삼각형
// Platform: BOJ
// URL: https://www.acmicpc.net/problem/27861
// Date: 2027-01-01

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
#define x first
#define y second
#define all(x) x.begin(), x.end()
#define mp make_pair

array<ld, 3> A[6];

array<ld, 3> cross(array<ld, 3> A, array<ld, 3> B) {
	return {A[1] * B[2] - A[2] * B[1], A[2] * B[0] - A[0] * B[2], A[0] * B[1] - A[1] * B[0]};
}

bool check(vector<int> V1, vector<int> V2) {
	auto orient = [&](array<ld, 3> a, array<ld, 3> b, array<ld, 3> c, array<ld, 3> d) {
		for (int i = 0; i < 3; i++) {
			b[i] -= a[i];
			c[i] -= a[i];
			d[i] -= a[i];
		}

		// (b X c) . d
		array<ld, 3> ret = cross(b, c);
		ld val = 0;
		for (int i = 0; i < 3; i++) val += ret[i] * d[i];
		return val > 0;
	};

	auto f = [&](array<ld, 3> a, array<ld, 3> b, array<ld, 3> c, array<ld, 3> p, array<ld, 3> q) {
		// pq 가 abc를 통과하는지

		if (orient(a, b, c, p) == orient(a, b, c, q)) return false;
		vector<bool> tmp = {orient(p, q, a, b), orient(p, q, b, c), orient(p, q, c, a)};
		return tmp[0] == tmp[1] && tmp[1] == tmp[2];
	};

	int cnt = 0;
	for (int i = 0; i < 3; i++) {
		for (int j = i + 1; j < 3; j++) { cnt += f(A[V2[0]], A[V2[1]], A[V2[2]], A[V1[i]], A[V1[j]]); }
	}
	return cnt == 1;
}

void solve() {
	int n = 6;
	vector<pair<int, int>> ans;
	for (int i = 0; i < n; i++) { cin >> A[i][0] >> A[i][1] >> A[i][2]; }
	for (int a = 1; a < n; a++) {
		for (int b = a + 1; b < n; b++) {
			// {1, a, b}

			vector<int> V1 = {0, a, b};
			vector<int> V2;
			for (int i = 1; i < n; i++) {
				if (i != a && i != b) V2.push_back(i);
			}

			if (check(V1, V2)) { ans.push_back(mp(a, b)); }
		}
	}
	cout << (int)ans.size() << '\n';
	for (auto [a, b] : ans) cout << a + 1 << ' ' << b + 1 << '\n';
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);

	int t = 1;
	// cin >> t;
	while (t--) { solve(); }
	return 0;
}

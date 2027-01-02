// Problem: 13819 - Dig or Climb
// Platform: BOJ
// URL: https://www.acmicpc.net/problem/13819
// Date: 2027-01-02

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;

#define x first
#define y second
#define all(x) x.begin(), x.end()
#define mp make_pair

pair<ld, ld> A[1010];
ld minH[1010][1010];

void solve() {
	int n;
	cin >> n;
	while (n) {
		ld vc, vw;
		cin >> vw >> vc;

		for (int i = 1; i <= n; i++) cin >> A[i].x >> A[i].y;

		for (int i = 1; i <= n; i++) {
			minH[i][i] = A[i].y;
			for (int j = i + 1; j <= n; j++) { minH[i][j] = min(minH[i][j - 1], A[j].y); }
		}

		vector<ld> D(n + 1);
		for (int i = 2; i <= n; i++) {
			D[i] = sqrtl((A[i].x - A[i - 1].x) * (A[i].x - A[i - 1].x) + (A[i].y - A[i - 1].y) * (A[i].y - A[i - 1].y));
		}
		vector<ld> dist(n + 1);
		for (int i = 2; i <= n; i++) {
			dist[i] = dist[i - 1] + D[i] / vw;
			for (int j = 1; j < i - 1; j++) {
				ld h = minH[j + 1][i - 1];
				if (A[j].y < h && A[i].y < h) {
					ld L = max(A[j].y, A[i].y);
					ld R = h;

					auto getCost = [&](ld H) {
						ld cost = 0, dist = 0;
						ld p1, p2;
						p1 = 1.0 * (H - A[j].y) / (A[j + 1].y - A[j].y);
						p2 = 1.0 * (H - A[i].y) / (A[i - 1].y - A[i].y);
						cost += 1.0 * D[j + 1] * p1 / vw;
						cost += 1.0 * D[i] * p2 / vw;
						dist = A[i - 1].x - A[j + 1].x + (A[j + 1].x - A[j].x) * (1 - p1) +
						       (A[i].x - A[i - 1].x) * (1 - p2);
						cost += dist / vc;
						return cost;
					};

					dist[i] = min(dist[i], min(getCost(L), getCost(R)) + dist[j]);
				}
			}
		}

		cout << setprecision(20);
		cout << dist[n] << '\n';

		cin >> n;
	}
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);

	int t = 1;
	// cin >> t;
	while (t--) { solve(); }
	return 0;
}

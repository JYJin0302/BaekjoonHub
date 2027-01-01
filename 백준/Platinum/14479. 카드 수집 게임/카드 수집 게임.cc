// Problem: 14479 - Card Collecting
// Platform: BOJ
// URL: https://www.acmicpc.net/problem/14479
// Date: 2027-01-01

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;

#define x first
#define y second
#define all(x) x.begin(), x.end()
#define mp make_pair

int n, s, k, d;
ld P[101];

ld dp[101][11][11];
// dp[현재 카드 종류 수][남은 뽑기 횟수][x] -> 새로 x장 추가될 확률

void init() {
	memset(dp, 0, sizeof dp);
	for (int tk = 0; tk <= k; tk++) {
		dp[n][tk][0] = 1;
		for (int c = 0; c < n; c++) {
			if (tk == 0) {
				dp[c][tk][0] = 1;
			} else {
				ld p = 1.0 * c / n;
				for (int j = 0; j <= min(tk, n - c); j++) {
					// c / n의 확률로 무효 -> (c, tk-1)
					dp[c][tk][j] += dp[c][tk - 1][j] * p;
					// 1- c/n으로 유효 -> (c+1,tk-1)
					if (j + 1 <= tk) dp[c][tk][j + 1] += dp[c + 1][tk - 1][j] * (1 - p);
				}
			}
		}
	}
}

ld dp2[10101][101];

ld getDp(int X, int Y) {
	// X : 현재 여유 카드 수, Y : distinct 카드 수
	if (dp2[X][Y] > -0.5) return dp2[X][Y];
	if (X >= (n - Y) * d) return dp2[X][Y] = 0;

	// play game
	ld win = P[Y];
	ld ret = 1;
	for (int j = 0; j <= k; j++) {
		// 새로 j개 카드 추가되는 확률
		if (Y + j <= n) ret += win * dp[Y][k][j] * getDp(X + k - j, Y + j);
	}

	ld ans = ret / win;
	if (X >= d) ans = min(ans, getDp(X - d, Y + 1));
	return dp2[X][Y] = ans;
}

void solve() {
	cin >> n >> s >> k >> d;
	for (int i = 0; i <= n; i++) cin >> P[i];

	init();

	for (int i = 0; i <= 10100; i++) {
		for (int j = 0; j <= 100; j++) { dp2[i][j] = -1; }
	}
	ld ans = getDp(0, s);
	cout << fixed << setprecision(15);
	cout << ans << '\n';
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);

	int t = 1;
	cin >> t;
	while (t--) { solve(); }
	return 0;
}

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128;

#define x first
#define y second
#define mp make_pair
#define all(x) x.begin(), x.end()

int N;
int C[505050];

pair<int, int> ans[505050];
pair<int, int> keyPos[505050];

void getAns(int x) {
	ans[x] = mp(x, x);
	// try right
	bool upd = 1;
	while (upd) {
		upd = 0;
		while (ans[x].y != N) {
			int pos = ans[x].y;
			// int ret = findKey(0, pos, keyType);
			int ret = keyPos[pos].x;
			if (ret == -1 || ret < ans[x].x) break;

			// can go through
			upd = 1;
			getAns(pos + 1);
			ans[x].y = ans[pos + 1].y;
			ans[x].x = min(ans[x].x, ans[pos + 1].x);
		}

		// try left
		while (ans[x].x != 1) {
			int pos = ans[x].x;
			if (pos == 1) break;
			// int keyType = C[pos - 1];
			// int ret = findKey(1, pos, keyType);
			int ret = keyPos[pos - 1].y;
			if (ret == -1 || ret > ans[x].y) break;

			int fx = pos - 1;
			ans[x].x = ans[fx].x;
			ans[x].y = max(ans[x].y, ans[fx].y);
			upd = 1;
		}
	}
}

void solve() {
	cin >> N;
	for (int i = 1; i < N; i++) cin >> C[i];

	vector<pair<int, int>> keys;

	for (int i = 1; i <= N; i++) {
		int b;
		cin >> b;
		while (b--) {
			int x;
			cin >> x;
			keys.push_back(mp(i, x));
		}
	}

	vector<int> lastKeyPos(N + 1, -1);
	int ix = 0;
	for (int i = 1; i < N; i++) {
		while (ix < (int)keys.size() && keys[ix].x <= i) {
			auto [a, b] = keys[ix++];
			lastKeyPos[b] = a;
		}

		keyPos[i].x = lastKeyPos[C[i]];
	}

	lastKeyPos = vector<int>(N + 1, -1);
	ix = (int)keys.size() - 1;
	for (int i = N; i > 1; i--) {
		while (ix >= 0 && keys[ix].x >= i) {
			auto [a, b] = keys[ix--];
			lastKeyPos[b] = a;
		}

		keyPos[i - 1].y = lastKeyPos[C[i - 1]];
	}

	for (int i = 1; i <= N; i++) { ans[i] = mp(-1, -1); }
	for (int i = 1; i <= N; i++) {
		if (ans[i].x == -1) { getAns(i); }
	}

	// for (int i = 1; i <= N; i++) {
	// 	int fi = i;
	// 	cout << "RES: " << i << " => " << ans[fi].x << ' ' << ans[fi].y << '\n';
	// }

	int q;
	cin >> q;
	while (q--) {
		int a, b;
		cin >> a >> b;

		if (ans[a].x <= b && b <= ans[a].y) cout << "YES\n";
		else cout << "NO\n";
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
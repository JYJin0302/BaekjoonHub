#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define x first
#define y second
#define mp make_pair
#define all(x) x.begin(), x.end()

int root[1000101];
int val[1000101];
int find(int n) {
	if (root[n] == n) return n;
	return root[n] = find(root[n]);
}

void solve() {
	int n;
	cin >> n;

	for (int i = 0; i <= n + 10; i++) {
		root[i] = i;
		val[i] = i;
	}

	int mx = 0;
	int dupCnt = 0;
	vector<int> dup(n + 10);
	vector<bool> chk(n + 10);

	for (int i = 0; i < n; i++) {
		int a, b;
		cin >> a >> b;
		a = min(a, n + 1);
		b = min(b, n + 1);
		int ta = find(a), tb = find(b);
		if (ta == tb) {
			int v = val[ta];
			if (v != -1) chk[v] = 1;
			val[ta] = -1;
		} else {
			int v = min(val[ta], val[tb]);
			if (val[ta] == -1 || val[tb] == -1) v = val[ta] + val[tb] + 1;
			if (v != -1) { chk[v] = 1; }
			if (val[ta] == -1 || val[tb] == -1) val[ta] = -1;
			else val[ta] = max(val[ta], val[tb]);
			root[tb] = ta;
		}

		if (a == b) {
			if (dup[a] == 0) {
				dup[a] = 1;
				if (mx > a) dupCnt++;
			}
		}

		while (chk[mx]) {
			if (dup[mx]) dupCnt++;
			mx++;
		}

		cout << mx - dupCnt + 1 << '\n';
	}
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int t = 1;
	// cin >> t;
	while (t--) solve();
	return 0;
}

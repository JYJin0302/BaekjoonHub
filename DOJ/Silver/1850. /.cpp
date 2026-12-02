#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ld = long double;

#define all(x) begin(x), end(x)
#define x first
#define y second
#define mp make_pair

void solve() {
	int n, q;
	cin >> n >> q;

	int l = 101, r = -1;
	for (int i = 0; i < n; i++) {
		int a, b;
		cin >> a >> b;

		l = min(l, a);
		r = max(r, a);
	}

	while (q--) {
		int t, a, b;
		cin >> t >> a >> b;
		if (t == 1) {
			l = min(l, a);
			r = max(r, a);
		} else {
			int ans = max(a * l + b * (100 - l), a * r + b * (100 - r));
			cout << ans << '\n';
		}
	}
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);

	int t = 1;
	// cin >> t;
	for (int i = 0; i < t; i++) { solve(); }
	return 0;
}
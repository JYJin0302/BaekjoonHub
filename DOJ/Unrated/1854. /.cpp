#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ld = long double;

#define all(x) begin(x), end(x)
#define x first
#define y second
#define mp make_pair

void solve() {
	int n;
	cin >> n;

	vector<int> pos = {0};

	vector<int> A(n + 1);
	for (int i = 1; i <= n; i++) {
		cin >> A[i];
		pos.push_back(A[i]);
	}
	sort(all(pos));
	pos.erase(unique(all(pos)), pos.end());

	int L = 0, R = (int)pos.size() - 1;
	bool dir = 0;  // 0 : left,1 : right

	int q;
	cin >> q;
	while (q--) {
		char c;
		cin >> c;
		if (c == '?') {
			int x;
			cin >> x;

			int p = A[x];
			if (L > R || p < pos[L] || p > pos[R]) cout << "N/A\n";
			else {
				int ret = 0;
				if (dir) ret = pos[R] - p;
				else ret = p - pos[L];

				if (ret == 0) cout << "N/A\n";
				else cout << ret << '\n';
			}
		} else {
			if (dir) {
				R--;
				dir = !dir;
			} else {
				L++;
				dir = !dir;
			}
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
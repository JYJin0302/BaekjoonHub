#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define x first
#define y second
#define mp make_pair
#define all(x) x.begin(), x.end()

string S[3];
void solve() {
	int n, d;
	cin >> n >> d;
	while (n + d) {
		for (int j = 0; j < 3; j++) cin >> S[j];

		vector<int> cnt(5);
		vector<int> T(n);
		for (int i = 0; i < n; i++) {
			if (S[0][i] == S[1][i] && S[1][i] == S[2][i]) {
				T[i] = 4;
				cnt[4]++;
			} else if (S[0][i] == S[1][i]) {
				T[i] = 1;
				cnt[1]++;
			} else if (S[0][i] == S[2][i]) {
				T[i] = 2;
				cnt[2]++;
			} else if (S[1][i] == S[2][i]) {
				T[i] = 3;
				cnt[3]++;
			} else {
				T[i] = 0;
				cnt[0]++;
			}
		}

		array<int, 3> curLim = {d, d, d};
		string ans(n, 'A');
		bool impo = 0;
		for (int i = 0; i < n; i++) {
			vector<char> lst;
			lst.push_back(S[0][i]);
			lst.push_back(S[1][i]);
			lst.push_back(S[2][i]);
			lst.push_back('A');
			sort(all(lst));
			lst.erase(unique(all(lst)), lst.end());

			cnt[T[i]]--;
			char nxt = '.';
			for (auto f : lst) {
				bool ok = 1;
				for (int j = 0; j < 3; j++) {
					if (S[j][i] != f) curLim[j]--;
					if (curLim[j] < 0) ok = 0;
				}

				if (!ok) {
					for (int j = 0; j < 3; j++) {
						if (S[j][i] != f) curLim[j]++;
					}
					continue;
				}

				// 남은 것들 채울 수 있는지 확인
				array<int, 3> rem = {cnt[0] + cnt[3], cnt[0] + cnt[2], cnt[0] + cnt[1]};
				int R = cnt[0];

				int nd = 0;
				for (int j = 0; j < 3; j++)
					if (rem[j] > curLim[j]) nd += rem[j] - curLim[j];

				if (nd <= R) {
					// ok
					nxt = f;
					break;
				}

				int rcnt = 0;
				for (int j = 0; j < 3; j++) {
					if (rem[j] > curLim[j]) rcnt++;
				}
				if (rcnt >= 2) {
					ok = 0;
					for (int j = 0; j < 3; j++) {
						if (S[j][i] != f) curLim[j]++;
					}
					continue;
				}

				ok = 0;
				for (int j = 0; j < 3; j++) {
					if (rem[j] > curLim[j]) {
						bool chk = 1;
						int q = rem[j] - curLim[j] - R;
						for (int k = 0; k < 3; k++) {
							if (k == j) continue;
							if (curLim[k] - rem[k] >= q) {
							} else chk = 0;
						}
						if (!chk) continue;
						else ok = 1;
					}
				}

				if (ok) {
					nxt = f;
					break;
				} else {
					for (int j = 0; j < 3; j++) {
						if (S[j][i] != f) curLim[j]++;
					}
				}
			}

			if (nxt == '.') {
				impo = 1;
				break;
			} else ans[i] = nxt;
		}
		if (impo) cout << -1 << '\n';
		else cout << ans << '\n';

		cin >> n >> d;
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

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

#define x first
#define y second
#define mp make_pair
#define all(x) x.begin(), x.end()

void solve() {
	int n;
	cin >> n;

	vector<int> A(n + 1), P(n + 1);
	for (int i = 1; i <= n; i++) {
		cin >> A[i];
		P[A[i]] = i;
	}

	vector<int> recL(n + 1), recR(n + 1);
	// 0 : 미정, 1 : 그쪽 방향이 더 큼, -1 더 작음

	set<int> st;
	st.insert(0);
	st.insert(n + 1);

	vector<ll> ans(n + 1);
	ll cur = 0;
	for (int i = 1; i <= n; i++) {
		int pos = P[i];
		auto r = st.lower_bound(pos);
		auto l = r;
		l--;

		int L = *l, R = *r;
		int L2 = L, R2 = R;
		if (L != 0) L2 = *(--l);
		if (R != n + 1) R2 = *(++r);

		// (L, pos]
		int len = 0;
		if (recR[R] >= 0) {
			len = n - pos + 1;
		} else len = R2 - pos;
		cur += 1ll * (pos - L) * len;

		// (L2, L]
		if (L2 < L) {
			int b = L - L2;
			if (recR[L] <= 0) {
				cur += 1ll * b * (n - pos + 1);
			} else {
				cur += 1ll * b * (R2 - pos);
				if (recR[R] == 1) {
					cur += 2ll * b * (n - R2 + 1);
				} else if (recR[R] == 0) {
				} else {
				}
			}
		}

		// [1, L2]
		if (L2 >= 1) {
			if (recR[L2] == 1) {
				if (recR[L] == 1) {
					cur += 1ll * L2 * (R2 - R);
					if (recR[R] == 1) {
						cur += 2ll * L2 * (n + 1 - R2);
					} else if (recR[R] == 0) {
					} else {
					}
				} else {
				}

			} else {
				cur += 1ll * L2 * (R - pos);
				if (recR[L] == -1) {
					cur += 2ll * L2 * (n - R + 1);
				} else {
					cur += 1ll * L2 * (R2 - R);
					if (recR[R] == 1) {
						cur += 2ll * L2 * (n + 1 - R2);
					} else if (recR[R] == 0) {
					} else {
					}
				}
			}
		}

		ans[i] = cur;

		// upd
		if (L > 0) {
			recR[L] = 1;
			recL[pos] = -1;
		}
		if (R <= n) {
			recL[R] = 1;
			recR[pos] = -1;
		}
		st.insert(pos);
	}

	for (int i = 1; i <= n; i++) cout << ans[i] << '\n';
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int t = 1;
	// cin >> t;
	while (t--) solve();
	return 0;
}

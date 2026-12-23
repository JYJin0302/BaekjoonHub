#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define x first
#define y second
#define mp make_pair
#define all(x) x.begin(), x.end()

int sz[101010];

vector<array<int, 3>> record;
ll ans = 0;
void add(int ix) {
	int sl = sz[ix - 1], sr = sz[ix + 1];
	record.push_back({ix, sl, sr});
	ans += 1ll * (sl + 1) * (sr + 1);
	int nl = ix - sl;
	int nr = ix + sr;
	int nlen = nr - nl + 1;
	sz[ix - 1] = sz[ix + 1] = 0;
	sz[nl] = sz[nr] = nr - nl + 1;
}

void rollback() {
	auto f = record.back();
	record.pop_back();
	ans -= 1ll * (f[1] + 1) * (f[2] + 1);
	int nl = f[0] - f[1];
	int nr = f[0] + f[2];
	int len = nr - nl + 1;
	sz[nl] = sz[nr] = 0;
	if (f[1]) { sz[nl] = sz[nl + f[1] - 1] = f[1]; }
	if (f[2]) { sz[nr] = sz[nr - f[2] + 1] = f[2]; }
}

void solve() {
	int n, q;
	cin >> n >> q;

	vector<int> A(n + 1);
	vector<pair<int, int>> B;
	B.push_back(mp(-1, -1));
	for (int i = 1; i <= n; i++) {
		cin >> A[i];
		B.push_back(mp(A[i], i));
	}
	sort(all(B));

	vector<ll> res(q);

	vector<pair<int, int>> pos(n + 1);
	for (int i = 1; i <= n; i++) {
		int x = B[i].x;
		pos[x].y = i;
		if (pos[x].x == 0) pos[x].x = i;
	}

	vector<array<int, 4>> Q;
	for (int i = 0; i < q; i++) {
		int a, b;
		cin >> a >> b;

		if (pos[a].x == 0 || pos[b].x == 0) continue;
		int l1 = pos[a].x, l2 = pos[a].y + 1;
		int r1 = pos[b].y, r2 = pos[b].x - 1;

		if (l1 <= r1) Q.push_back({l1, r1, 1, i});
		if (l2 <= r1) Q.push_back({l2, r1, -1, i});
		if (l1 <= r2) Q.push_back({l1, r2, -1, i});
		if (l2 <= r2) Q.push_back({l2, r2, 1, i});
	}

	int Bc = n / sqrt(max(1, (int)Q.size()));
	if (Bc == 0) Bc = 1;

	sort(all(Q), [&](const auto& q1, const auto& q2) {
		if (q1[0] / Bc != q2[0] / Bc) return q1[0] / Bc < q2[0] / Bc;
		return q1[1] < q2[1];
	});

	int qi = 0;
	int qn = (int)Q.size();
	while (qi < qn) {
		int x = Q[qi][0] / Bc;
		int lim = (x + 1) * Bc;  // r값이 lim 이상인 경우 L 왔다갔다 시행

		int pre = lim - 1;
		while (qi < qn && Q[qi][0] / Bc == x) {
			int l = Q[qi][0];
			int r = Q[qi][1];
			int mul = Q[qi][2];
			int ix = Q[qi][3];
			qi++;
			if (l > r) continue;

			if (r < lim) {
				for (int j = l; j <= r; j++) {
					int ix = B[j].y;
					add(ix);
				}
				res[ix] += mul * ans;
				// cout << "RES: " << l << ' ' << r << " => " << ans << '\n';
				while (!record.empty()) rollback();
			} else {
				for (int j = r; j > pre; j--) {
					int ix = B[j].y;
					add(ix);
				}
				pre = r;

				for (int j = lim - 1; j >= l; j--) {
					int ix = B[j].y;
					add(ix);
				}
				res[ix] += mul * ans;
				// cout << "RES: " << l << ' ' << r << " => " << ans << '\n';
				for (int j = lim - 1; j >= l; j--) rollback();
			}
		}

		while (!record.empty()) rollback();
	}

	for (auto f : res) cout << f << '\n';
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int t = 1;
	// cin >> t;
	while (t--) solve();
	return 0;
}

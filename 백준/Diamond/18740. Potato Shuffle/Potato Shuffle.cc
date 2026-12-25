#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define x first
#define y second
#define mp make_pair
#define all(x) x.begin(), x.end()

const int mod = 1e9 + 7;

int root[101010];
int sz[101010];
int find(int n) {
	if (root[n] == n) return n;
	return root[n] = find(root[n]);
}

ll fastPow(ll b, ll ex) {
	ll ret = 1;
	while (ex) {
		if (ex & 1) ret = ret * b % mod;
		b = b * b % mod;
		ex >>= 1;
	}
	return ret;
}
ll F[101010];
ll invF[101010];
void solve() {
	int n, k;
	cin >> n >> k;

	F[0] = 1;
	for (int i = 1; i <= n + 5; i++) F[i] = F[i - 1] * i % mod;
	invF[n + 5] = fastPow(F[n + 5], mod - 2);
	for (int i = n + 4; i >= 0; i--) { invF[i] = invF[i + 1] * (i + 1) % mod; }

	vector<int> A(n);
	for (auto& i : A) cin >> i;

	int tar = k >> 1;
	if (tar * 2 <= k) tar++;

	vector<int> pos(n);
	int cnt = 0;
	vector<pair<int, int>> U;

	vector<pair<int, int>> lst;
	for (int i = 0; i < n; i++) {
		if (A[i] >= tar) {
			cnt++;
			if (A[i] < k) U.push_back(mp(k - A[i], cnt));
		} else {
			pos[i] = cnt;
			lst.push_back(mp(A[i], cnt));
		}
	}

	for (int i = 0; i <= cnt + 1; i++) root[i] = i;
	sort(all(lst));
	reverse(all(lst));
	sort(all(U));
	reverse(all(U));

	int ux = 0;
	int lx = 0;
	ll ans = 1;
	while (lx < (int)lst.size()) {
		auto [a, b] = lst[lx++];
		while (ux < (int)U.size() && U[ux].x >= a) {
			int ix = U[ux].y;
			ux++;
			int f1 = find(ix - 1);
			int f2 = find(ix);
			if (f1 != f2) {
				root[f2] = f1;
				sz[f1] += sz[f2];
			}
			sz[f1]++;
		}

		int cc = 1;
		while (lx < (int)lst.size() && lst[lx].x == a && find(lst[lx].y) == find(b)) {
			lx++;
			cc++;
		}

		int fx = find(b);
		// cout << a << ' ' << b << " => " << sz[fx] << ' ' << cc << '\n';
		ll mul = F[sz[fx] + cc];
		mul = mul * invF[cc] % mod;
		mul = mul * invF[sz[fx]] % mod;
		ans = ans * mul % mod;
		// sz[fx] + cc C cc
		sz[fx] += cc;
	}

	cout << ans << '\n';
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);

	int t = 1;
	// cin >> t;
	while (t--) { solve(); }
	return 0;
}
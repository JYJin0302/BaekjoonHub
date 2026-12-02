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

	vector<ll> A(n);
	for (auto& i : A) cin >> i;

	vector<ll> D(n);
	for (int i = 0; i < n; i++) { D[i] = A[(i + 1) % n] - A[i]; }

	bool zero = 0;
	for (int i = 0; i < n; i++) {
		if (D[i] == 0) { zero = 1; }
	}

	if (!zero) {
		vector<ll> neg, pos;
		for (auto f : D) {
			if (f < 0) neg.push_back(f);
			else pos.push_back(f);
		}

		queue<ll> q_neg, q_pos;
		ll S = A[0];
		if (S < 0) {
			int i1 = 0, i2 = (int)neg.size() - 1;
			for (int j = 0; j <= 1000000; j++) {
				S += pos[i1] - neg[i2];
				i1 = (i1 + 1) % (int)pos.size();
				i2 = (i2 - 1 + (int)neg.size()) % (int)neg.size();
				if (S >= 0) break;
			}
			for (int j = 0; j < (int)pos.size(); j++) {
				q_pos.push(pos[i1]);
				i1 = (i1 + 1) % (int)pos.size();
			}
			for (int j = 0; j < (int)neg.size(); j++) {
				i2 = (i2 + 1) % (int)neg.size();
				q_neg.push(neg[i2]);
			}
		} else {
			int i1 = 0, i2 = (int)pos.size() - 1;
			for (int j = 0; j <= 1000000; j++) {
				ll nS = S + neg[i1] - pos[i2];
				if (nS < 0) break;
				S = nS;
				i1 = (i1 + 1) % (int)neg.size();
				i2 = (i2 - 1 + (int)pos.size()) % (int)pos.size();
			}

			for (int j = 0; j < (int)pos.size(); j++) {
				i2 = (i2 + 1) % (int)pos.size();
				q_pos.push(pos[i2]);
			}
			for (int j = 0; j < (int)neg.size(); j++) {
				q_neg.push(neg[i1]);
				i1 = (i1 + 1) % (int)neg.size();
			}
		}

		vector<ll> ans = {S};
		while (1) {
			if (!q_neg.empty() && S + q_neg.front() >= 0) {
				S += q_neg.front();
				q_neg.pop();
			} else {
				if (q_pos.empty()) break;
				S += q_pos.front();
				q_pos.pop();
			}
			ans.push_back(S);
		}

		ans.pop_back();
		for (auto f : ans) cout << f << ' ';
		cout << '\n';
		return;
	}

	// zero 존재

	vector<ll> ans(n, -1e9);
	for (int i = 0; i < n; i++) {
		if (D[i] == 0) {
			int ni = (i + 1) % n;
			ans[i] = A[i];
			ans[ni] = A[ni];

			if (A[i] < 0 || A[ni] < 0) {
				cout << -1 << '\n';
				return;
			}
		}
	}

	for (int i = 0; i < n; i++) {
		if (ans[i] != -1e9) continue;

		if (i == 0) {
			int l = 0, r = 0;
			while (D[r] != 0) r++;
			while (1) {
				int tl = (l + n - 1) % n;
				if (D[tl] == 0) break;
				l = tl;
			}
			// li, li+1, .., n-1, 0, 1, 2, ..., r

			vector<int> V;
			for (int j = l; j < n; j++) V.push_back(A[j]);
			for (int j = 0; j <= r; j++) V.push_back(A[j]);

			ll S = A[l];
			int dist = n - l;
			vector<ll> neg, pos;
			for (int j = 0; j < (int)V.size() - 1; j++) {
				ll dif = V[j + 1] - V[j];
				if (dif < 0) neg.push_back(dif);
				else pos.push_back(dif);
			}

			vector<ll> negS = {0}, posS = {0};
			for (auto f : neg) { negS.push_back(negS.back() + f); }
			for (auto f : pos) { posS.push_back(posS.back() + f); }

			ll curS = S;
			int ansi = -1;
			for (int j = 0; j <= dist; j++) {
				if (j < (int)negS.size() && dist - j < (int)posS.size()) {
					ll newS = S + negS[j] + posS[dist - j];
					if (newS >= 0) {
						curS = newS;
						ansi = j;
					}
				}
			}

			assert(ansi != -1);
			queue<ll> q_pos, q_neg;
			for (int j = 0; j < ansi; j++) { q_neg.push(neg[j]); }
			for (int j = 0; j < dist - ansi; j++) { q_pos.push(pos[j]); }

			int curIdx = (l + 1) % n;
			while (1) {
				if (!q_neg.empty() && S + q_neg.front() >= 0) {
					S += q_neg.front();
					q_neg.pop();
				} else {
					S += q_pos.front();
					q_pos.pop();
				}
				ans[curIdx] = S;
				if (curIdx == 0) break;
				curIdx = (curIdx + 1) % n;
			}
			assert(ans[0] == curS);

			for (int j = ansi; j < (int)neg.size(); j++) { q_neg.push(neg[j]); }
			for (int j = dist - ansi; j < (int)pos.size(); j++) { q_pos.push(pos[j]); }

			curIdx++;
			while (1) {
				if (!q_neg.empty() && S + q_neg.front() >= 0) {
					S += q_neg.front();
					q_neg.pop();
				} else {
					if (q_pos.empty()) break;
					S += q_pos.front();
					q_pos.pop();
				}
				ans[curIdx] = S;
				curIdx = (curIdx + 1) % n;
			}

		} else {
			queue<ll> q_pos, q_neg;
			ll S = A[i - 1];

			for (int j = i; j <= n; j++) {
				ll val = D[j - 1];
				if (val > 0) q_pos.push(val);
				else q_neg.push(val);
				if (j == n || D[j] == 0) break;
			}

			int ix = i;
			while (1) {
				if (!q_neg.empty() && S + q_neg.front() >= 0) {
					S += q_neg.front();
					q_neg.pop();
				} else {
					if (q_pos.empty()) break;
					S += q_pos.front();
					q_pos.pop();
				}
				ans[ix] = S;
				ix = (ix + 1) % n;
			}
		}
	}
	for (auto f : ans) {
		if (f < 0) {
			cout << "-1\n";
			return;
		}
	}
	for (auto f : ans) cout << f << ' ';
	cout << '\n';
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);

	int t = 1;
	// cin >> t;
	for (int i = 0; i < t; i++) { solve(); }
	return 0;
}
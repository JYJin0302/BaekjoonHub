// Problem: 32605 - Karaoke Compression
// Platform: BOJ
// URL: https://www.acmicpc.net/problem/32605
// Date: 2027-01-01

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define x first
#define y second
#define all(x) x.begin(), x.end()
#define mp make_pair

tuple<vector<int>, vector<int>, vector<int>> SuffixArray(const string& s, bool emp = false) {
	int len = s.size(), n = len + emp, m = max(n, 257);
	vector<int> sa(n), lcp(n), pos(n), tmp(n), cnt(m);
	if (!n) return {sa, lcp, pos};
	auto srt = [&]() {
		fill(cnt.begin(), cnt.end(), 0);
		for (int x : pos) ++cnt[x];
		partial_sum(cnt.begin(), cnt.end(), cnt.begin());
		for (int i = n - 1; i >= 0; --i) sa[--cnt[pos[tmp[i]]]] = tmp[i];
	};
	for (int i = 0; i < n; ++i) {
		sa[i] = tmp[i] = i;
		pos[i] = i < len ? (unsigned char)s[i] + 1 : 0;
	}
	srt();
	for (int k = 1; k < n; k *= 2) {
		int p = 0;
		for (int i = n - k; i < n; ++i) tmp[p++] = i;
		for (int i : sa)
			if (i >= k) tmp[p++] = i - k;
		srt();
		tmp[sa[0]] = 0;
		for (int i = 1; i < n; ++i) {
			int a = sa[i - 1], b = sa[i];
			tmp[b] = tmp[a] + (pos[a] != pos[b] || a + k >= n || b + k >= n || pos[a + k] != pos[b + k]);
		}
		swap(pos, tmp);
		if (pos[sa.back()] + 1 == n) break;
	}
	if (n == 1) pos[0] = 0;
	for (int i = 0, j = 0; i < n; ++i, j = max(0, j - 1)) {
		if (!pos[i]) {
			j = 0;
			continue;
		}
		int a = sa[pos[i] - 1];
		while (a + j < len && i + j < len && s[a + j] == s[i + j]) ++j;
		lcp[pos[i]] = j;
	}
	return {sa, lcp, pos};
}

void solve() {
	string s;
	cin >> s;

	auto ret = SuffixArray(s);
	int n = (int)s.size();

	vector<int> sa = get<0>(ret);
	vector<int> lcp = get<1>(ret);
	vector<int> pos = get<2>(ret);

	vector<int> tmp;
	tmp.reserve(n);
	int ans = n * 2;
	for (int len = 1; len <= n; len++) {
		int ix = 0;
		while (ix < n) {
			tmp.clear();

			tmp.push_back(sa[ix]);
			while (ix + 1 < n && lcp[ix + 1] >= len) {
				ix++;
				tmp.push_back(sa[ix]);
			}
			ix++;

			// getcount
			int cnt = 0;
			sort(all(tmp));
			int pre = -1;
			for (auto f : tmp) {
				if (pre == -1 || pre <= f - len) {
					pre = f;
					cnt++;
				}
			}

			ans = min(ans, len + n - (len - 1) * cnt);
		}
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

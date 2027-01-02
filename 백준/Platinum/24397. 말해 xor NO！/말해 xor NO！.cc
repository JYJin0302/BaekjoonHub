// Problem: 24397 - 말해 xor NO!
// Platform: BOJ
// URL: https://www.acmicpc.net/problem/24397
// Date: 2027-01-02

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define x first
#define y second
#define all(x) x.begin(), x.end()
#define mp make_pair

struct Node {
	Node* ch[2];
	int cnt;
	Node() {
		cnt = 0;
		ch[0] = ch[1] = nullptr;
	}
};

Node *A, *B;

void insert(Node* root, int x, int step = 29) {
	root->cnt++;
	if (step < 0) { return; }

	if (x & (1 << step)) {
		if (!root->ch[1]) { root->ch[1] = new Node(); }
		insert(root->ch[1], x, step - 1);
	} else {
		if (!root->ch[0]) { root->ch[0] = new Node(); }
		insert(root->ch[0], x, step - 1);
	}
}

int n, m, k;
ll ans = 0;
void getAns(Node* L, Node* R, int step = 29) {
	if (!L || !R) return;
	if (step == -1) return;
	if (k & (1 << step)) {
		ll v1 = 0, v2 = 0;
		if (L->ch[0]) v1 = L->ch[0]->cnt;
		if (R->ch[0]) v2 = R->ch[0]->cnt;
		ans += v1 * v2;

		v1 = 0, v2 = 0;
		if (L->ch[1]) v1 = L->ch[1]->cnt;
		if (R->ch[1]) v2 = R->ch[1]->cnt;
		ans += v1 * v2;

		getAns(L->ch[0], R->ch[1], step - 1);
		getAns(L->ch[1], R->ch[0], step - 1);
	} else {
		getAns(L->ch[0], R->ch[0], step - 1);
		getAns(L->ch[1], R->ch[1], step - 1);
	}
}

void solve() {
	cin >> n >> m >> k;

	A = new Node();
	B = new Node();
	for (int i = 0; i < n; i++) {
		int x;
		cin >> x;
		insert(A, x);
	}
	for (int i = 0; i < m; i++) {
		int x;
		cin >> x;
		insert(B, x);
	}

	getAns(A, B);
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

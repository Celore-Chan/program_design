#include<iostream>
#include<vector>
#include<string>
#include<algorithm>

#define INT_MAX       2147483647
using namespace std;

class FenwickTree {
	int size = 0;
	vector<long long> tree;
	int lowbit(int idx) {
		return idx & (-idx);
	}

public:
	FenwickTree(int n) :size(n) {
		tree.resize(n + 1, 0);
	}
	~FenwickTree(){}
	void initialize(const vector<long long>& val) {
		tree.resize(size + 1, 0);
		for (int i = 1; i <= size; i++) {
			tree[i] += val[i];
			int j = i + lowbit(i);
			if (j <= size)tree[j] += tree[i];
		}
	}
	void update(int idx, long long delta) {
		while (idx <= size) {
			tree[idx] += delta;
			idx += lowbit(idx);
		}
	}
	long long query(int idx) {
		long long res = 0;
		while (idx > 0) {
			res += tree[idx];
			idx -= lowbit(idx);
		}
		return res;
	}
	long long range_query(int l, int r) {
		return query(r) - query(l - 1);
	}
};

int main() {
	int n, q;
	cin >> n >> q;
	vector<long long> orin(n + 1);
	FenwickTree ft(n);

	for (int i = 1; i <= n; i++) {
		long long x;
		cin >> x;
		orin[i] = x;
	}
	ft.initialize(orin);

	while (q--) {
		int op;
		cin >> op;
		if (op == 1) {
			int idx;
			long long delta;
			cin >> idx >> delta;
			ft.update(idx, delta);
		}
		else {
			int l, r;
			cin >> l >> r;
			cout << ft.range_query(l, r) << "\n";
		}
	}

	return 0;
}
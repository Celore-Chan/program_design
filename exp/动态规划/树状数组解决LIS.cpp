#include<iostream>
#include<vector>
#include<stack>
#include<algorithm>
using namespace std;
#define LLMAX     9223372036854775807ll

class FenwickTree {
	vector<int> tree;
	int size = 0;
public:
	FenwickTree(int n) :size(n), tree(n + 1, 0) {}
	void update(int idx, int val) {
		while (idx <= size) {
			tree[idx] = max(tree[idx], val);
			idx += idx & -idx;
		}
	}
	int query(int idx) {
		int maxcnt = 0;
		while (idx > 0) {
			maxcnt = max(maxcnt, tree[idx]);
			idx -= idx & -idx;
		}
		return maxcnt;
	}
};

int main() {
	int n, maxnum = 0;
	cin >> n;
	vector<int> val(n);
	
	
	for (int i = 0; i < n; i++) {
		cin >> val[i];
		if (val[i] > maxnum)maxnum = val[i];
	}
	FenwickTree ft(maxnum);

	for (int i = 0; i < n; i++) {
		ft.update(val[i], ft.query(val[i] - 1) + 1);
	}

	cout << ft.query(maxnum);
	return 0;
}
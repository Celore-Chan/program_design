#include<iostream>
using namespace std;
bool ccol[10], crow[10];
int x[100], xsize, tot, cnt, n = 0, k = 0;

int row(int x) {
	return x / n;
}

int col(int x) {
	return x % n;
}

bool check() {
	if (cnt == k) {
		tot++;
		return 0;
	}
	else
		return 1;
}

void find(int idx) {
	if (idx >= xsize)
		return;

	find(idx + 1);
	if (crow[row(x[idx])] == 0 && ccol[col(x[idx])] == 0) {//能不能下棋
		crow[row(x[idx])] = 1;
		ccol[col(x[idx])] = 1;
		cnt++;
	}
	else
		return;//没下过棋可以剪枝

	if (check())//下完棋就可以剪枝
		find(idx + 1);

	crow[row(x[idx])] = 0;
	ccol[col(x[idx])] = 0;
	cnt--;

}

int main() {
	char c;
	while (1) {
		xsize = 0;
		tot = 0;
		cnt = 0;
		cin >> n >> k;
		if (n == -1 && k == -1)
			return 0;

		for (int i = 0; i < n * n; i++) {
			cin >> c;
			if (c == '#')
				x[xsize++] = i;
		}

		for (int i = 0; i < 10; i++) {
			crow[i] = 0;
			ccol[i] = 0;
		}


		find(0);
		cout << tot << "\n";
	}

	return 0;
}
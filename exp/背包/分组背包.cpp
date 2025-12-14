#include<iostream>
#include<vector>

using namespace std;

int main() {
	int n, v;
	int mk = 0;
	long long mv = 0;
	cin >> n >> v;
	vector<int> w(n), c(n), k(n);
	vector<long long> val(v + 1, 0);

	for (int i = 0; i < n; i++) {
		cin >> w[i] >> c[i] >> k[i];
		if (k[i] > mk)mk = k[i];
	}
	vector<vector<int>>type(mk + 1);
	for (int i = 0; i < n; i++) {
		type[k[i]].emplace_back(i);
	}

	for (int i = 1; i <= mk; i++) {
		for (int j = 0; j <= v; j++) {
			for (auto& idx : type[i]) {
				if (j >= w[idx]) {
					long long tmp = val[j - w[idx]] = max(val[j - w[idx]], val[j] + c[idx]);
					if (mv < tmp)mv = tmp;
				}
			}
		}
	}
	cout << mv;

	return 0;
}

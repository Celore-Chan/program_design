#include<iostream>
#include<vector>
using namespace std;
#define MOD 998244353

int main() {
	int n, m, k;
	cin >> n >> m >> k;
	vector<bool> unsafe(n + 1, false);
	vector<int> cnt(n + 1, 0);
	int sum = 1;
	cnt[0] = 1;

	while (m--) {
		int idx;
		cin >> idx;
		unsafe[idx] = true;
	}

	for (int i = 1; i <= k; i++) {
		if (unsafe[i])continue;
		cnt[i] = sum;
		sum = (sum + cnt[i]) % MOD;
	}

	for (int i = k + 1; i <= n; i++) {
		sum = sum - cnt[i - k - 1];
		if (sum < 0)
			sum += MOD;

		if (unsafe[i]) 
			continue;

		cnt[i] = sum;
		sum = (sum + cnt[i]) % MOD;
	}
	cout << cnt[n];

	return 0;
}
#include<iostream>
#include<vector>

using namespace std;
#define INT_MAX       2147483647

int main() {
	int n, res = 0;
	cin >> n;
	vector<int> amt(n * 2 + 1), sum(n * 2 + 1, 0);
	vector<vector<int>> min_dp(2 * n + 1, vector<int>(2 * n + 1, INT_MAX)), max_dp(2 * n + 1, vector<int>(2 * n + 1, 0));
	for (int i = 1; i <= n; i++) {
		cin >> amt[i];
		amt[n + i] = amt[i];
	}
	for (int i = 1; i <= 2 * n; i++) {
		sum[i] = amt[i] + sum[i - 1];
		max_dp[i][i] = min_dp[i][i] = 0;
	}

	for (int len = 2; len <= n; len++) {
		for (int i = 1; i + len - 1 <= 2 * n; i++) {
			int j = i + len - 1;
			for (int k = i; k < j; k++) {
				min_dp[i][j] = min(min_dp[i][j], min_dp[i][k] + min_dp[k + 1][j] + sum[j] - sum[i - 1]);
				max_dp[i][j] = max(max_dp[i][j], max_dp[i][k] + max_dp[k + 1][j] + sum[j] - sum[i - 1]);
			}
		}
	}
	int minnum = INT_MAX, maxnum = 0;
	for (int i = 1; i <= n; i++) {
		minnum = min(minnum, min_dp[i][i + n - 1]);
		maxnum = max(maxnum, max_dp[i][i + n - 1]);
	}
	cout << minnum << "\n" << maxnum;

	return 0;
}
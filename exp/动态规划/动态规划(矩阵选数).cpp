#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
#define MAX     9223372036854775807ll

int main() {
	int n;
	cin >> n;
	vector<vector<long long>> m(3, vector<long long>(n + 1));
	vector<vector<long long>> dp(3, vector<long long>(n + 1, MAX));
	for (int i = 0; i < 3; i++) {
		m[i][0] = 0;
		dp[i][1] = 0;
	}

	for (int i = 0; i < 3; i++) {
		for (int j = 1; j <= n; j++)
			cin >> m[i][j];
	}

	for (int i = 2; i <= n; i++) {
		for (int j = 0; j < 3; j++) {
			for (int z = 0; z < 3; z++)
				dp[j][i] = min(dp[j][i], dp[z][i - 1] + abs(m[z][i - 1] - m[j][i]));
		}
	}

	cout << min(dp[2][n], min(dp[0][n], dp[1][n]));
	return 0;
}
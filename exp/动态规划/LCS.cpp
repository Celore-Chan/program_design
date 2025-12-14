#include<iostream>
#include<vector>
#include<stack>
#include<algorithm>
using namespace std;
#define LLMAX     9223372036854775807ll

int main() {
	int n, m;
	cin >> n >> m;
	vector<int> val1(n + 1), val2(m + 1);
	vector<vector<int>> cnt(m + 1, vector<int>(n + 1, 0));

	for (int i = 0; i < n; i++)
		cin >> val1[i + 1];
	for (int i = 0; i < m; i++)
		cin >> val2[i + 1];

	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			if (val1[i] == val2[j])
				cnt[j][i] = cnt[j - 1][i - 1] + 1;
			else
				cnt[j][i] = max(cnt[j - 1][i], cnt[j][i - 1]);
		}
	}
	cout << cnt[m][n];

	return 0;
}
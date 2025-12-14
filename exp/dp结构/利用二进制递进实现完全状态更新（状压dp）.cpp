#include<iostream>
#include<vector>

using namespace std;
#define INT_MAX       2147483647
typedef long long ll;

int main() {
	int n, k;
	cin >> n >> k;
	int S = 1 << n;
	vector<int> v(n);
	vector<vector<ll>> dp(n, vector<ll>(S, 0));//选中当前选中v[i]且状态是s的情况下可选次数是多少？
	for (int i = 0; i < n; i++) 
		dp[i][1 << i] = 1;
	
	for (int i = 0; i < n; i++) 
		cin >> v[i];
	
	
	for (int s = 0; s < S; s++) {
		for (int i = 0; i < n; i++) {
			if (!(s & (1 << i)))continue;
			for (int j = 0; j < n; j++) {
				if (s & (1 << j))continue;
				if (abs(v[i] - v[j]) > k)
					dp[j][s | (1 << j)] += dp[i][s];
			}
		}
	}

	ll res = 0;
	for (int i = 0; i < n; i++) 
		res += dp[i][S - 1];
	cout << res;

	return 0;
}
/*
1
0 1
1 1
0 0 1
1 0 1
0 1 1
1 1 1
0 0 0 1
1 0 0 1
0 1 0 1
0 0 1 1
1 0 1 1
0 1 1 1
1 1 1 1
以二进制递增的方式进行遍历，能保证以当前状态为基础对下一个进行更新的状态不会出现在当前状态之前，即当前状态已是实际方案数
*/
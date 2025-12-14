#include<iostream>
#include<vector>

using namespace std;
#define INT_MAX       2147483647
typedef long long ll;

bool inrow(int s) {
	if (!(s & (s << 1)))
		return 1;
	else 
		return 0;
}

bool berow(int s, int t) {
	if (!(s & t) && !(s & (t << 1)) && !(s & (t >> 1)))
		return 1;
	else
		return 0;
}

int main() {
	int n, k, S;
	cin >> n >> k;

	vector<int> states;
	for (int i = 0; i < (1 << n); i++) {
		if (inrow(i))
			states.emplace_back(i);
	}
	S = states.size();

	vector<vector<bool>> comb(S, vector<bool>(S, 0));
	for (int i = 0; i < S; i++) {
		for (int j = 0; j < S; j++) {
			if (berow(states[i], states[j]))
				comb[i][j] = 1;
		}
	}

	vector<vector<vector<ll>>> dp(n + 1, vector<vector<ll>>(k + 1, vector<ll>(S, 0)));
	for (int s = 0; s < S; s++) {
		if (__builtin_popcount(states[s]) <= k)
			dp[1][__builtin_popcount(states[s])][s] = 1;
	}

	for (int i = 2; i <= n; i++) {
		for (int j = 0; j <= k; j++) {
			for (int s = 0; s < S; s++) {
				if (__builtin_popcount(states[s]) > j)continue;
				for (int t = 0; t < S; t++) {
					if (comb[s][t])
						dp[i][j][s] += dp[i - 1][j - __builtin_popcount(states[s])][t];
				}
			}
		}
	}

	ll res = 0;
	for (int i = 0; i < S; i++) {
		res += dp[n][k][i];
	}
	cout << res;
	
	return 0;
}
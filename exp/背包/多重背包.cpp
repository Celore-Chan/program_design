#include<iostream>
#include<vector>

using namespace std;

int main() {
	int n, v, load = 0, take = 0;
	long long maxv = 0;
	cin >> n >> v;
	vector<int> w(n), c(n), k(n);
	vector<long long> val(v + 1, 0);//存放当前容量的最大价值

	for (int i = 0; i < n; i++) {
		cin >> w[i] >> c[i] >> k[i];
	}

	for (int i = 0; i < n; i++) {
		bool flg = 1;
		for (int z = 1; z <= k[i]; z++) {
			for (int j = w[i]; j <= v; j++) {
				long long tmp = val[j - w[i]];
				val[j - w[i]] = max(val[j - w[i]], val[j] + c[i]);
				if (tmp != val[j - w[i]])flg = 0;
				tmp = val[j - w[i]];
				//cout << j - w[i] << ":" << val[j - w[i]] << "\n";
				if (maxv < tmp)maxv = tmp;
			}
			if (w[i] * z > v || flg)
				break;
		}
	}
	cout << maxv;

	return 0;
}

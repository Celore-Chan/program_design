#include<iostream>
#include<vector>

using namespace std;

int main() {
	int n, v, load = 0, take = 0;
	long long maxv = 0;
	cin >> n >> v;
	vector<int> w(n), c(n), val(v + 1, 0);

	for (int i = 0; i < n; i++) {
		cin >> w[i] >> c[i];
	}
	//cout << "\n";

	for (int i = 0; i < n; i++) {
		//cout << w[i] << ":\n";
		for (int j = w[i]; j <= v; j++) {	
			long long tmp = val[j - w[i]] = max(val[j - w[i]], val[j] + c[i]);
			if (maxv < tmp)maxv = tmp;
			//cout << j - w[i] << ":" << val[j - w[i]] << "\n";
		}
		//cout << "\n";
	}
	cout << maxv;

	return 0;
}

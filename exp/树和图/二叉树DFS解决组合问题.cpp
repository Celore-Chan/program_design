#include<iostream>
using namespace std;
bool chk[10000];
int n, k, x[10000], tot = 0, cnt = 0;

bool prime(int n)
{
	if (n == 1) return false;
	if (n == 2) return true;
	for (int i = 2; i * i <= n; i++)
		if (n % i == 0) return false;
	return true;
}

bool check() {
	if (cnt == k) {
		int sum = 0, amt = 0;
		for (int i = 0; i < n; i++) {
			if (chk[i]) {
				sum += x[i];
				amt++;
			}
			if (amt == k) {
				if (prime(sum))
					tot++;
				break;
			}
		}
		return 1;
	}
	return 0;
}

void find(int idx) {
	if (idx >= n)
		return;

	find(idx + 1);
	chk[idx] = 1;
	cnt++;
	if (!check()) 
		find(idx + 1);
	
	chk[idx] = 0;
	cnt--;
}

int main() {
	cin >> n >> k;
	for (int i = 0; i < n; i++) 
		cin >> x[i];
	find(0);
	cout << tot;

	return 0;
}
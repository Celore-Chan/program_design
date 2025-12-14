#include<iostream>
#include<vector>

using namespace std;
#define INT_MAX       2147483647
typedef long long ll;
int MOD;

class matrix {
	
	int row = 0, col = 0;
public:
	vector<ll> x;
	matrix(int n, int m) :row(n), col(m) {
		x.resize(row * col, 0);
	}
	matrix(const matrix& rhs) {
		x = rhs.x;
		row = rhs.row;
		col = rhs.col;
	}
	~matrix() {}

	void diagonalization() {
		if (row != col)return;
		x.resize(row * col, 0);
		for (int i = 0; i < row; i++) {
			int idx = i * col + i;
			x[idx] = 1;
		}
	}

	void philize() {
		row = col = 2;
		x.resize(4);
		x[0] = x[1] = x[2] = 1;
		x[3] = 0;
	}

	void init() {
		x.resize(2);
		x[0] = x[1] = 1;
		row = 2;
		col = 1;
	}

	matrix operator*(const matrix& rhs)const {
		matrix tmp(row, rhs.col);
		for (int i = 0; i < row; i++) {
			for (int j = 0; j < rhs.col; j++) {
				int ridx = i * rhs.col + j;
				for (int k = 0; k < col; k++) {
					int idx1 = i * col + k, idx2 = k * rhs.col + j;
					tmp.x[ridx] = (tmp.x[ridx] + x[idx1] * rhs.x[idx2]) % MOD;
				}
			}
		}

		return tmp;
	}

	matrix supow(int n) {
		matrix tmp(*this);
		this->diagonalization();
		while (n) {
			if (n & 1)(*this) = (*this) * tmp;
			tmp = tmp * tmp;
			n >>= 1;
		}

		return *this;
	}

	void display() {
		for(int i=0;i<row;i++){
			for (int j = 0; j < col; j++) {
				int idx = i * col + j;
				cout << x[idx] << " ";
			}
			cout << "\n";
		}
	}
};

int main() {
	int t, n;
	cin >> t;
	while (t--) {
		cin >> n >> MOD;
		if (n < 3) {
			cout << 1 << "\n";
			continue;
		}
		n -= 2;

		matrix s(2, 1), phim(2, 2);
		s.init();
		//s.display();
		phim.philize();
		//phim.display();
		phim.supow(n);
		s = s * phim;
		cout << s.x[0] << "\n";
	}

	return 0;
}
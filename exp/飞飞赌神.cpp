#include<iostream>
using namespace std;

int nums, suits;
int tot[10];
bool marks[4][25];

template<class T>
void mswap(T& a, T& b) {
	T t;
	t = a;
	a = b;
	b = t;
}

class Poke {
	
public:
	int suits;
	int nums;
	bool operator >(const Poke& rhs) {
		return this->nums > rhs.nums;
	}
	Poke& operator=(const Poke& rhs) {
		this->suits = rhs.suits;
		this->nums = rhs.nums;
		return *this;
	}

	void set(int num, int suit) {
		nums = num;
		suits = suit;
	}

};

void sort(Poke a[]) {//理牌
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 4 - i; j++) {
			if (a[j] > a[j + 1])
				mswap(a[j], a[j + 1]);
		}
	}
}

bool straight_flush(Poke a[]) {//同花顺
	for (int i = 1; i < 5; i++) {
		if (a[i].suits != a[0].suits)
			return 0;
		if (a[i].nums - i != a[0].nums)
			return 0;
	}
	return 1;
}

bool fok(Poke a[]) {//四张
	if (a[0].nums == a[1].nums)
		return a[1].nums == a[2].nums && a[2].nums == a[3].nums;
	else {
		return a[1].nums == a[2].nums && a[2].nums == a[3].nums && a[3].nums == a[4].nums;
	}
}

bool full_house(Poke a[]) {//三带二
	if (a[2].nums == a[1].nums)
		return a[0].nums == a[1].nums && a[3].nums == a[4].nums;
	else
		return a[1].nums == a[0].nums && a[2].nums == a[3].nums && a[3].nums == a[4].nums;
}

bool flush(Poke a[]) {//同花
	for (int i = 1; i < 5; i++) {
		if (a[i].suits != a[0].suits)
			return 0;
	}
	return 1;
}

bool straight(Poke a[]) {//顺子
	for (int i = 1; i < 5; i++) {
		if (a[i].nums - i != a[0].nums)
			return 0;
	}
	return 1;
}

bool same(int begin, int cnt, Poke a[]) {
	for (int i = begin + 1; i < (begin + cnt); i++) {
		if (a[i].nums != a[begin].nums)
			return 0;
	}
	return 1;
}

bool tok(Poke a[]) {//三张
	return same(0, 3, a) || same(1, 3, a) || same(2, 3, a);
}

bool pairs(Poke a[]) {//对子
	return same(0, 2, a) || same(1, 2, a) || same(2, 2, a) || same(3, 2, a);
}

bool two_pairs(Poke a[]) {//二对
	return (same(0, 2, a) && same(2, 2, a)) || (same(0, 2, a) && same(3, 2, a)) || (same(1, 2, a) && same(3, 2, a));
}

void check(Poke a[]) {
	Poke b[5];
	for (int i = 0; i < 5; i++) 
		b[i] = a[i];
	sort(b);

	if (straight_flush(b))
		tot[0]++;
	else if (fok(b))
		tot[1]++;
	else if (full_house(b))
		tot[2]++;
	else if (flush(b))
		tot[3]++;
	else if (straight(b))
		tot[4]++;
	else if (tok(b))
		tot[5]++;
	else if (two_pairs(b))
		tot[6]++;
	else if (pairs(b))
		tot[7]++;
	else
		tot[8]++;
}

void insert(Poke a[], int card_1, int card_2) {
	a[0].set(card_1 % nums, card_1 / nums);
	a[1].set(card_2 % nums, card_2 / nums);

	for (int i = 0; i < nums * suits; i++) {
		if (marks[i / nums][i % nums])
			continue;
		a[2].set(i % nums, i / nums);
		marks[i / nums][i % nums] = 1;
		for (int j = 0; j < nums * suits; j++) {
			if (marks[j / nums][j % nums])
				continue;
			a[3].set(j % nums, j / nums);
			marks[j / nums][j % nums] = 1;
			for (int k = 0; k < nums * suits; k++) {
				if (marks[k / nums][k % nums])
					continue;
				a[4].set(k % nums, k / nums);
				marks[k / nums][k % nums] = 1;
				check(a);
				marks[k / nums][k % nums] = 0;
			}
			marks[j / nums][j % nums] = 0;
		}
		marks[i / nums][i % nums] = 0;
	}

}

int main() {
	for (int i = 0; i < 4; i++) 
		for (int j = 0; j < 25; j++) 
			marks[i][j] = 0;
	Poke card[5];
	int a1, a2, b1, b2;
	cin >> nums >> suits >> a1 >> b1 >> a2 >> b2;
	marks[b1][a1] = 1;
	marks[b2][a2] = 1;

	insert(card, a1 + b1 * nums, a2 + b2 * nums);

	for (int i = 0; i < 9; i++) 
		cout << tot[i] / 6 << " ";
	cout << "\n";

	return 0;
}
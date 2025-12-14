#include<iostream>
#include<set>
#include<vector>
#include<algorithm>

using namespace std;

int main() {
	int m, op;
	string s;
	cin >> m;
	set<string> notebook;

	for (int i = 0; i < m; i++) {
		cin >> op;
		switch (op) {
		case 1:
			cin >> s;
			if (notebook.count(s))
				cout << "found" << "\n";
			else {
				notebook.insert(s);
				cout << "write" << "\n";
			}
			break;

		case 2:
			cin >> s;
			if (!notebook.count(s))
				cout << "not found" << "\n";
			else {
				notebook.erase(s);
				cout << "erased" << "\n";
			}
			break;

		case 3:
			string result;
			if (notebook.empty()) {
				cout << "\n";
				break;
			}
			for (const auto& word:notebook) 
				result += word + " ";
			cout << result << "\n";
			break;
		}
	}

	return 0;
}
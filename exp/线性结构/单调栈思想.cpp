#include <iostream>
#include<stack>
#include <vector>
#include<queue>
#include<algorithm>

using namespace std;

int main() {
    stack<int> stk;
    vector<long long> v;
    int n;
    long long x, max = 0;
    cin >> n;

    for (int i = 0; i < n; i++) {
        cin >> x;
        v.push_back(x);
    }

    for (int i = 0; i < n; i++) {
        if (stk.empty() || v[i] >= v[stk.top()])
            stk.push(i);
        else {
            while (!stk.empty() && v[i] < v[stk.top()]) {
                int idx = stk.top();
                stk.pop();
                if (!stk.empty()) {
                    long long s = (i - stk.top() - 1) * v[idx];
                    if (s > max)
                        max = s;
                }
                else {
                    long long s = (i - idx) * v[idx];
                    if (s > max)
                        max = s;
                }
            }
            stk.push(i);
        }
    }

    while (!stk.empty()) {
        int idx = stk.top();
        stk.pop();
        if (!stk.empty()) {
            long long s = (n - stk.top() - 1) * v[idx];
            if (s > max)
                max = s;
        }
        else {
            long long s = (n - idx) * v[idx];
            if (s > max)
                max = s;
        }
    }

    cout << max;

    return 0;
}
#include <iostream>
#include <vector>
#include<queue>
#include<algorithm>

using namespace std;

class min_queue {
    int* val = new int[1000];
    int front = 0;
    int rear = 0;
    int size = 0;
    int len = 1000;
public:
    min_queue(){}
    ~min_queue() {
        delete[]val;
    }
    int realr() {
        if (rear == 0)
            return len - 1;
        else
            return rear - 1;
    }
    void push(const int&);
    void pop();
    int top() {
        return val[front];
    }
};

void min_queue::push(const int& x) {
    if (size == 0) {
        front = 0;
        rear = 1;
        val[0] = x;
        size++;
        return;
    }
    else if (size == len) {
        int* tmp = new int[size * 2];
        len = size * 2;
        int idx = front;
        for (int i = 0; i < size; i++) 
            tmp[i] = val[idx++];
        tmp[size++] = x;
        front = 0;
        rear = size;
        delete[] val;
        val = tmp;
        return;
    }
    
    while (x < val[realr()]) {
        size--;
        rear = realr();
        if (size == 0)
            break;
    }
    val[rear] = x;
    size++;
    rear++;
    if (rear == len)
        rear = 0;
}

void min_queue::pop() {
    if (size == 0)
        return;
    int tmp = val[front++];
    if (front == len)
        front = 0;
    size--;
}

class max_queue {
    int* val = new int[1000];
    int front = 0;
    int rear = 0;
    int size = 0;
    int len = 1000;
public:
    max_queue() {}
    ~max_queue() {
        delete[] val;
    }
    int realr() {
        if (rear == 0)
            return len - 1;
        else
            return rear - 1;
    }
    void push(const int&);
    void pop();
    int top() {
        return val[front];
    }
};

void max_queue::push(const int& x) {
    if (size == 0) {
        front = 0;
        rear = 1;
        val[0] = x;
        size++;
        return;
    }
    else if (size == len) {
        int* tmp = new int[size * 2];
        len = size * 2;
        int idx = front;
        for (int i = 0; i < size; i++)
            tmp[i] = val[idx++];
        tmp[size++] = x;
        front = 0;
        rear = size;
        delete[] val;
        val = tmp;
        return;
    }

    while (x > val[realr()]) {
        size--;
        rear = realr();
        if (size == 0)
            break;
    }
    val[rear] = x;
    size++;
    rear++;
    if (rear == len)
        rear = 0;
}

void max_queue::pop() {
    if (size == 0)
        return;
    int tmp = val[front++];
    if (front == len)
        front = 0;
    size--;
}

int main() {
    min_queue nq;
    max_queue xq;
    queue<int> q;
    vector<int> min, max;

    int n, k, x, cnt = 0;
    cin >> n >> k;
    n += 1;

    while (n--) {
        while (cnt == k) {
            min.push_back(nq.top());
            max.push_back(xq.top());
            if (xq.top() == q.front())
                xq.pop();
            if (nq.top() == q.front())
                nq.pop();
            q.pop();
            cnt--;
        }

        if (n > 0) {
            cin >> x;
            nq.push(x);
            xq.push(x);
            q.push(x);
            cnt++;
        }
    }

    for (int i : min)
        cout << i << " ";
    cout << "\n";
    for (int i : max)
        cout << i << " ";

    return 0;
}
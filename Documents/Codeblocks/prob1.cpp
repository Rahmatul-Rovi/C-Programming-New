#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int main() {
    priority_queue<int> left; // Max heap
    priority_queue<int, vector<int>, greater<int>> right; // Min heap
    int n;

    while (cin >> n && n != 0) {
        if (n == -1) {
            int median = left.top();
            cout << median << " " << flush; // <-- fix to show output
            left.pop();
            // Rebalance
            if (left.size() < right.size()) {
                left.push(right.top());
                right.pop();
            }
        } else {
            if (left.empty() || n <= left.top()) {
                left.push(n);
            } else {
                right.push(n);
            }

            // Rebalance to ensure left has equal or 1 more element than right
            if (left.size() > right.size() + 1) {
                right.push(left.top());
                left.pop();
            } else if (right.size() > left.size()) {
                left.push(right.top());
                right.pop();
            }
        }
    }

    cout << endl; // optional: clean output line
    return 0;
}

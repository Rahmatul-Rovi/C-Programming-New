#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        vector<int> p(n);
        for (int i = 0; i < n; ++i) {
            cin >> p[i];
        }

        // Find the largest k such that we can sort the array using subarrays of length k.
        int k = 1;
        for (int len = 1; len <= n; ++len) {
            bool canSort = true;
            for (int i = 0; i <= n - len; ++i) {
                vector<int> temp = p;
                sort(temp.begin() + i, temp.begin() + i + len);
                if (is_sorted(temp.begin(), temp.end())) {
                    k = len;
                    canSort = true;
                    break;
                }
            }
            if (!canSort) break;
        }

        // Sort the permutation using operations on subarrays of length k.
        vector<pair<int, int>> operations;
        while (!is_sorted(p.begin(), p.end())) {
            for (int i = 0; i <= n - k; ++i) {
                vector<int> temp = p;
                sort(temp.begin() + i, temp.begin() + i + k);
                if (is_sorted(temp.begin(), temp.end())) {
                    operations.push_back({i + 1, 1});
                    p = temp;
                    break;
                }
            }
        }

        // Output the result for this test case.
        cout << k << endl;
        cout << operations.size() << endl;
        for (const auto &op : operations) {
            cout << op.first << " " << op.second << endl;
        }
    }

    return 0;
}
